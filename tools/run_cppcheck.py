"""Run cppcheck at its deepest level over the projects, it has to print nothing (C-515 of docs/STYLE-C.md).

    python3 tools/run_cppcheck.py [PROJECT ...]

Without projects everything in lectures/ and case-studies/ is read. tools/cppcheck-list.txt names the few findings that
stay, each with its reason. Another version finds other things, so it has to be 2.22: tools/install_cppcheck.sh builds it.
CPPCHECK names a program that is not on the PATH. The exit code is 1 when something is found.
"""

import argparse
import os
import re
import shutil
import subprocess
import sys

import style_c

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

VERSION = '2.22'

# findings that stay, one on each line: file, name of the finding, reason
LIST_FILE = 'tools/cppcheck-list.txt'

# folders with one project in each folder below them
PROJECT_FOLDERS = ('lectures', 'case-studies')

OPTIONS = ['--enable=all', '--inconclusive', '--check-level=exhaustive', '--std=c99', '--quiet', '--suppress=missingIncludeSystem',
           '--suppress=checkersReport', '--suppress=unmatchedSuppression', '--template={file}:{line}: {id}: {message}',
           '--template-location=']


def list_projects():
    """Return the paths of the folders with code."""
    return ['%s/%s' % (folder, name) for folder in PROJECT_FOLDERS if os.path.isdir(os.path.join(ROOT, folder))
            for name in sorted(os.listdir(os.path.join(ROOT, folder))) if os.path.isdir(os.path.join(ROOT, folder, name))]


def read_list():
    """Return the findings that stay as (path, name)."""
    allowed = set()
    with open(os.path.join(ROOT, LIST_FILE), encoding='utf-8') as file:
        for number, line in enumerate(file, 1):
            fields = line.split(None, 2)
            if not fields or line.startswith('#'):
                continue
            if len(fields) < 3:
                sys.exit('%s:%d: the line is not "file name reason"' % (LIST_FILE, number))
            allowed.add((fields[0], fields[1]))
    return allowed


def is_argv(name, message):
    """Tell whether a finding wants const at argv, which main cannot have (C-211)."""
    return name == 'constParameter' and "'argv'" in message


def main():
    """Run cppcheck and print what is not on the list."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('projects', nargs='*', metavar='PROJECT', help='for example lectures/001_subject')
    arguments = parser.parse_args()
    projects = [os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, '/') for path in arguments.projects] or list_projects()
    program = shutil.which(os.environ.get('CPPCHECK') or 'cppcheck')
    version = subprocess.run([program, '--version'], stdout=subprocess.PIPE, universal_newlines=True, check=True).stdout if program else ''
    if not re.search(r'\b%s\b' % re.escape(VERSION), version):
        print('cppcheck %s is not installed: bash tools/install_cppcheck.sh, or name it with CPPCHECK' % VERSION, file=sys.stderr)
        return 2

    # each project alone, so that two programs with the same names do not mix; none of them uses all of the shared tools
    allowed, found = read_list(), []
    shared = os.path.relpath(style_c.find_shared_folder(ROOT), ROOT)
    for project in projects:
        output = subprocess.run([program] + OPTIONS + ['-I', shared, project], cwd=ROOT, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT, universal_newlines=True, check=False).stdout
        for path, number, name, message in re.findall(r'(?m)^([^\s:]+):(\d+): (\w+): (.*)$', output):
            is_shared = path.startswith(shared + '/') and name in ('unusedFunction', 'staticFunction')
            if (path, name) not in allowed and not is_argv(name, message) and not is_shared:
                found.append('%s:%s: %s: %s' % (path, number, name, message))
    print('\n'.join(found + ['cppcheck: %d findings in %d projects' % (len(found), len(projects))]))
    return 1 if found else 0


if __name__ == '__main__':
    sys.exit(main())
