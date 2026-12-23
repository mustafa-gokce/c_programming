"""Check the style of the C and the CMake files, the rules are in docs/STYLE-C.md and docs/STYLE-CMAKE.md.

    python3 tools/check_style.py [--fix] [FILE ...]

Each finding is printed as path:line: rule: message, the exit code is 1 when there is a finding.
--fix first repairs what is only layout: the C files with clang-format 18, the CMake files with a formatter of its own.
Without files everything is checked: examples/, case-studies/ and the CMake files of tools/.
style-exceptions.txt lists the places where a lecture has to show what a rule forbids, and the first examples, which are
older than a rule.
"""

import argparse
import os
import re
import sys

import style_c
import style_cmake

# folders with one project in each folder below them
PROJECT_FOLDERS = ('examples', 'case-studies')

# files outside the projects that follow the style too
SHARED_FILES = ('tools/mingw-w64.cmake', 'tools/strict_warnings.cmake')

EXCEPTIONS_FILE = 'style-exceptions.txt'


def is_c(path):
    """Tell whether a path is a C file."""
    return path.endswith(('.h', '.c'))


def is_cmake(path):
    """Tell whether a path is a CMake file."""
    return path.endswith('.cmake') or os.path.basename(path) == 'CMakeLists.txt'


def list_files(root):
    """Return the paths of all files that follow the style."""
    paths = [path for path in SHARED_FILES if os.path.exists(os.path.join(root, path))]
    for folder in PROJECT_FOLDERS:
        for base, folders, names in os.walk(os.path.join(root, folder)):
            folders[:] = sorted(name for name in folders if not re.match(r'^(\..*|build(-.*)?)$', name))
            relative = os.path.relpath(base, root).replace(os.sep, '/')
            paths += [path for path in ('%s/%s' % (relative, name) for name in sorted(names))
                      if is_c(path) or is_cmake(path)]
    return paths


def expand_range(root, path):
    """Return the folders of a range of examples such as examples/01-24/, None for another path."""
    match = re.match(r'^examples/([0-9]+)-([0-9]+)/$', path)
    if match is None:
        return None
    base = os.path.join(root, 'examples')
    numbers = [(re.match(r'^[0-9]+(?=_)', name), name) for name in (sorted(os.listdir(base)) if os.path.isdir(base) else ())]
    return ['examples/%s/' % name for number, name in numbers
            if number and int(match.group(1)) <= int(number.group(0)) <= int(match.group(2))]


def read_exceptions(root):
    """Return the exceptions as (path, rule) and the findings of the file itself."""
    every_rule = style_c.RULES + style_cmake.RULES
    exceptions, findings = [], []
    path = os.path.join(root, EXCEPTIONS_FILE)
    if not os.path.exists(path):
        return exceptions, findings
    with open(path, encoding='utf-8') as file:
        for number, line in enumerate(file, 1):
            if line.strip() == '' or line.startswith('#'):
                continue
            fields = line.split(None, 2)
            rules = every_rule if fields[1:2] == ['all'] else fields[1:2]
            folders = expand_range(root, fields[0])
            if len(fields) < 3 or rules[0] not in every_rule:
                findings.append((EXCEPTIONS_FILE, number, 'S-001', 'the line is not "path rule reason"'))
            elif folders is None and not os.path.exists(os.path.join(root, fields[0])):
                findings.append((EXCEPTIONS_FILE, number, 'S-001', 'the path does not exist'))
            else:
                exceptions += [(folder, rule) for folder in folders or [fields[0]] for rule in rules]
    return exceptions, findings


def is_excepted(finding, exceptions):
    """Tell whether an exception allows a finding."""
    return any(finding[2] == rule and (finding[0] == path or (path.endswith('/') and finding[0].startswith(path)))
               for path, rule in exceptions)


def main():
    """Check the files and print the findings."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('files', nargs='*', help='files to check, every file without one')
    parser.add_argument('--fix', action='store_true', help='repair the layout first')
    parser.add_argument('--root', default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                        help='folder of the repository (default: the repository of this tool)')
    arguments = parser.parse_args()
    root = os.path.abspath(arguments.root)
    paths = [os.path.relpath(os.path.abspath(path), root).replace(os.sep, '/') for path in arguments.files]
    for path in paths:
        if not os.path.isfile(os.path.join(root, path)) or not (is_c(path) or is_cmake(path)):
            parser.error('%s is not a C or CMake file' % path)
    paths = paths or list_files(root)
    exceptions, findings = read_exceptions(root)

    # check every file, the C files need the formatter
    formatter = None
    if any(is_c(path) for path in paths):
        formatter = style_c.find_formatter()
        if formatter is None:
            print('clang-format 18 is not installed: python3 -m pip install clang-format==18.1.8, or name it with '
                  'CLANG_FORMAT', file=sys.stderr)
            return 2
    for path in paths:
        if is_c(path):
            layout_excepted = is_excepted((path, 0, 'C-101'), exceptions)
            findings += style_c.check(root, path, formatter, arguments.fix and not layout_excepted)
        else:
            layout_excepted = is_excepted((path, 0, 'M-101'), exceptions)
            findings += style_cmake.check(root, path, arguments.fix and not layout_excepted)
    if not arguments.files:
        findings += style_c.check_projects(root, PROJECT_FOLDERS)

    # show the findings
    findings = sorted(set(finding for finding in findings if not is_excepted(finding, exceptions)))
    for finding in findings:
        print('%s:%d: %s: %s' % finding)
    print('style: %d findings in %d files' % (len(findings), len(paths)))
    return 1 if findings else 0


if __name__ == '__main__':
    sys.exit(main())
