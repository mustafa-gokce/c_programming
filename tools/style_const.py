"""Find the places where const is missing (C-306, C-307 and C-607 of docs/STYLE-C.md), used by check_style.py.

The compiler decides: in a copy of the project every variable, parameter, member and pointer gets const, one at a time. When the
compiler says nothing new, nothing changes this value and const is missing. The next round starts with the const that was
found, because one can make another possible.
A project that did not change since the last check is not compiled again, build/style-const.json keeps its findings.
"""

import collections
import concurrent.futures
import hashlib
import json
import os
import queue
import re
import shutil
import subprocess
import tempfile

import style_c

# results of the last check
CACHE_FILE = 'build/style-const.json'

# file with the warnings of tools/build.py
WARNINGS_FILE = 'tools/strict_warnings.cmake'

# These functions take a const text or array and return a pointer without const, so a change through it would stay hidden.
# The other branch of ?: never runs, but it gives the result the const of the argument.
SEARCH_FUNCTIONS = """#include <stdlib.h>
#include <string.h>
#define strchr(text, character) (1 ? strchr((text), (character)) : (text))
#define strrchr(text, character) (1 ? strrchr((text), (character)) : (text))
#define strstr(text, part) (1 ? strstr((text), (part)) : (text))
#define strpbrk(text, characters) (1 ? strpbrk((text), (characters)) : (text))
#define memchr(bytes, byte, size) (1 ? memchr((bytes), (byte), (size)) : (bytes))
#define bsearch(key, items, count, size, compare) (1 ? bsearch((key), (items), (count), (size), (compare)) : (items))
"""

# type of a declaration without const, its stars, its name and the brackets of an array
WORDS = (r'(?P<type>(?!(?:const|return|goto|else|case|typedef|va_list)\b)(?:(?:struct|union|enum|unsigned|long) )*\w+) '
         r'(?P<stars>\**)(?P<name>\w+)(?P<brackets>(?:\[[^=;]*\])*)')
LOCAL = re.compile(r'^(?P<start>\s+(?:static )?)' + WORDS + r'(?= =|;)')
LOOP = re.compile(r'^(?P<start>\s*for \()' + WORDS + r'(?= =)')
MEMBER = re.compile(r'^(?P<start>\s+)' + WORDS + r'(?=;)')
OUTSIDE = re.compile(r'^(?P<start>(?:static |extern )?)' + WORDS + r'(?=\s*=|\s*$)')
PARAMETER = re.compile(r'^(?P<start>\s*)' + WORDS + r'\s*$')

# statement that changes a variable, one of its elements or one of its members
CHANGE = r'(\+\+|--)%s\b|(?<![\w.>])%s(\[[^=;]*\]|\.\w+)* ([-+*/%%&|^]|<<|>>)?= '


class Place:
    """One place without const: what is found there, where the word would stand, as (path, offset), and its guards.

    A guard is (path, first offset, last offset, text), it changes the code only while the compiler looks at this place.
    """

    def __init__(self, rule, message, path, number, offsets, guards=()):
        self.rule = rule
        self.message = message
        self.path = path
        self.number = number
        self.offsets = offsets
        self.guards = list(guards)


class Project:
    """The C files of one project with their items, the paths are relative to the project."""

    def __init__(self, root, path):
        self.path = path
        self.folder = os.path.join(root, path)
        self.sources, self.items, self.starts = {}, {}, {}
        for base, folders, names in os.walk(self.folder):
            folders[:] = sorted(name for name in folders if not re.match(r'^(\..*|build(-.*)?)$', name))
            for name in sorted(names):
                if name.endswith(('.h', '.c')):
                    full_path = os.path.join(base, name)
                    file = os.path.relpath(full_path, self.folder).replace(os.sep, '/')
                    source = style_c.Source(full_path, '%s/%s' % (path, file))
                    self.sources[file] = source
                    self.items[file] = style_c.read_items(source)
                    self.starts[file] = [0] + [match.end() for match in re.finditer('\n', source.text)]

    def write(self, folder, offsets, guards):
        """Write the files with const at these offsets and with the texts of some guards into a folder."""
        for file, source in self.sources.items():
            text, previous = '', 0
            edits = [(offset, offset, 'const ') for path, offset in offsets if path == file]
            for first, last, words in sorted(edits + [guard[1:] for guard in guards if guard[0] == file]):
                text += source.text[previous:first] + words
                previous = last
            path = os.path.join(folder, file)
            os.makedirs(os.path.dirname(path), exist_ok=True)
            with open(path, 'w', encoding='utf-8', newline='\n') as output:
                output.write(text + source.text[previous:])

    def list_guards(self, file, match, first_line, last_line):
        """Return the guards of a pointer to a struct: what its members point to counts as a part of the struct.

        Without them the list of sortLoans(struct LoanList *list) could be const, although its loans change.
        """
        guards, start = [], self.starts[file][first_line - 1]
        if not match.group('stars') + match.group('brackets'):
            return guards
        lines = [line for path, items in self.items.items() for item in items
                 if item.body_line and item.get_head() == match.group('type')
                 for line in self.sources[path].code_lines[item.body_line:item.last_line]]
        code = '\n'.join(self.sources[file].code_lines[first_line - 1:last_line])
        for member in filter(None, map(MEMBER.match, lines)):
            if member.group('stars') != '*':
                continue
            pattern = r'(?<![\w.>])%s(\[[^\]]*\])?(->|\.)%s\b' % (match.group('name'), member.group('name'))
            for use in re.finditer(pattern, code):
                guards.append((file, start + use.start(), start + use.end(), '(1 ? %s : (const %s *) %s)' % (
                    use.group(0), member.group('type'), use.group(0))))
        return guards

    def list_sources(self):
        """Return the files that are compiled: the sources, and the test header, which no source beside it includes."""
        return [file for file in self.sources if file.endswith('.c') or os.path.basename(file) == style_c.TEST_HEADER]

    def list_compiled(self, files):
        """Return the sources that show a change of these files: every source after a header."""
        if set(map(os.path.basename, files)) == {style_c.TEST_HEADER}:
            return list(files)
        if any(file.endswith('.h') for file in files):
            return [file for file in self.sources if file.endswith('.c')]
        return [file for file, source in self.sources.items() if file.endswith('.c') and (file in files or any(
            re.search(r'(?m)^\s*#\s*include "(?:[^"]*/)?%s"' % re.escape(os.path.basename(changed)), source.text)
            for changed in files))]


def split_parameters(project, file, item):
    """Return the parameters of a function as (offset, text), an empty list for (void)."""
    code = '\n'.join(project.sources[file].code_lines)
    start = code.index(item.get_function().group('name') + '(', project.starts[file][item.first_line - 1])
    start = code.index('(', start) + 1
    parameters, first, depth = [], start, 0
    for index in range(start, len(code)):
        character = code[index]
        if depth == 0 and character in ',)':
            parameters.append((first, code[first:index]))
            first = index + 1
            if character == ')':
                break
        depth += {'(': 1, '[': 1, ')': -1, ']': -1}.get(character, 0)
    return parameters


def list_parameters(project, file, item):
    """Return the places of the parameters of one definition, a pointer changes in the declarations too."""
    places, name = [], item.get_function().group('name')
    is_static = item.get_head().startswith('static ')
    others = [(path, other) for path in ([file] if is_static else project.sources) for other in project.items[path]
              if other is not item and not other.body_line and other.get_function() is not None
              and other.get_function().group('name') == name and (is_static or not other.get_head().startswith('static '))]
    for index, (offset, text) in enumerate(split_parameters(project, file, item)):
        match = PARAMETER.match(text)
        if match is None or len(match.group('stars')) + match.group('brackets').count('[') > 1 and '*' in match.group('stars'):
            continue
        start = offset + match.start('type')
        number = project.sources[file].text.count('\n', 0, start) + 1
        if not match.group('stars') and not match.group('brackets'):
            places.append(Place('C-307', 'value parameter %s never changes and is not const' % match.group('name'), file, number,
                                [(file, start)]))
            continue
        offsets = [(file, start)]
        for path, other in others:
            parameters = split_parameters(project, path, other)
            other_match = PARAMETER.match(parameters[index][1]) if index < len(parameters) else None
            if other_match is not None:
                offsets.append((path, parameters[index][0] + other_match.start('type')))
        places.append(Place('C-306', 'nothing is written through %s and it does not point to const' % match.group('name'), file,
                            number, offsets, project.list_guards(file, match, item.body_line, item.last_line)))
    return places


def get_last_line(source, number, last_line):
    """Return the last line of the block in which a variable is declared, the formatter gives each block its indentation."""
    depth = len(source.get_line(number)) - len(source.get_line(number).lstrip())
    for following in range(number + 1, last_line + 1):
        line = source.get_code_line(following)
        if line.strip() and not line.startswith(' ' * depth) and not line.startswith('#'):
            return following
    return last_line


def list_places(project):
    """Return every place of a project where const may be missing."""
    places = []
    variables = [OUTSIDE.match(item.head) for items in project.items.values() for item in items
                 if item.get_function() is None and not item.is_type()]
    tables = set(match.group('type') for match in variables if match is not None)
    for file, source in project.sources.items():
        def add(number, match, is_everywhere=False, last_line=0):
            """Add the place of a declaration that starts on a line."""
            name, start = match.group('name'), match.start('type')
            offsets = [(file, project.starts[file][number - 1] + start)]
            if is_everywhere:
                offsets += [(path, project.starts[path][item.first_line - 1] + other.start('type'))
                            for path in project.sources for item in project.items[path] if item.head.startswith('extern ')
                            for other in (OUTSIDE.match(item.get_head()),) if other and other.group('name') == name]
            if match.group('stars'):
                rule, message = 'C-306', 'nothing is written through %s and it does not point to const' % name
            else:
                rule, message = 'C-607', '%s never changes and is not const' % name
            code = '\n'.join(source.code_lines[number:last_line])
            if match.group('stars') or not re.search(CHANGE % (name, name), code):
                guards = project.list_guards(file, match, number + 1, last_line)
                places.append(Place(rule, message, file, number, offsets, guards))

        for item in project.items[file]:
            is_function = item.get_function() is not None
            if is_function and item.body_line:
                # parameters and local variables
                if item.get_function().group('name') != 'main':
                    places += list_parameters(project, file, item)
                for number in range(item.body_line, item.last_line + 1):
                    line = source.get_code_line(number)
                    match = LOCAL.match(line)
                    loop = LOOP.match(line)
                    if match is not None:
                        add(number, match, last_line=get_last_line(source, number, item.last_line))
                    elif loop is not None and loop.group('stars'):
                        add(number, loop)
            elif item.body_line and re.match(r'^(struct|union) \w+$', item.get_head()):
                # members that get their value in the braces, and pointers in a struct of which a table is made
                is_struct = item.get_head().startswith('struct ')
                for number in range(item.body_line, item.last_line + 1):
                    match = MEMBER.match(source.get_code_line(number))
                    if match is not None and (item.get_head() in tables if match.group('stars') else is_struct):
                        add(number, match)
            elif not is_function and not item.is_type() and not re.match(r'^(typedef|extern)\b', item.head):
                # variables outside the functions
                match = OUTSIDE.match(item.head)
                if match is not None:
                    add(item.first_line, match, not item.head.startswith('static '))
    return places


class Compiler:
    """The compiler with the strict warnings, it only reads the files and writes nothing."""

    def __init__(self, root, name):
        self.root = root
        self.name = name
        with open(os.path.join(root, WARNINGS_FILE), encoding='utf-8') as file:
            warnings = re.findall(r'(?m)^\s+(-(?:W|pedantic)[\w=-]+)$', file.read())
        # a const that is lost on the way is only a warning here, so a file with such a place is still checked
        self.warnings = [warning for warning in warnings if warning not in ('-Werror', '-pedantic-errors')]
        self.warnings.append('-Wno-duplicated-branches')
        self.version = subprocess.run([name, '--version'], stdout=subprocess.PIPE, check=True).stdout.decode('utf-8', 'replace')

    def read(self, folder, file, header):
        """Return the warnings and errors of a source, each with its file and line, and whether one of them is an error."""
        command = [self.name, '-std=c99', '-fsyntax-only', '-fdiagnostics-color=never'] + self.warnings + [
            '-I', style_c.find_shared_folder(self.root), '-include', header, file]
        result = subprocess.run(command, cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=False,
                                env=dict(os.environ, LC_ALL='C'))
        messages = re.findall(r'(?m)^(.+?:\d+)(?::\d+)?: ((?:warning|error|fatal error): .*)$',
                              result.stdout.decode('utf-8', 'replace'))
        return collections.Counter(messages), result.returncode != 0


def find_places(project, compiler, jobs, is_free):
    """Return the places of a project where const is missing, and the sources that the compiler does not accept.

    A place that an exception frees stays as it is, so it makes no other const possible.
    """
    places = [place for place in list_places(project) if not is_free('%s/%s' % (project.path, place.path), place.rule)]
    found, offsets = [], []
    with tempfile.TemporaryDirectory(prefix='style-const-') as base:
        header = os.path.join(base, 'search_functions.h')
        with open(header, 'w', encoding='ascii') as file:
            file.write(SEARCH_FUNCTIONS)
        folders = queue.Queue()
        for index in range(jobs):
            folders.put(os.path.join(base, str(index)))

        def compile_with(more, guards, files):
            """Compile files with const at more offsets than before, return the messages of each."""
            folder = folders.get()
            try:
                project.write(folder, offsets + more, guards)
                return {file: compiler.read(folder, file, header) for file in files}
            finally:
                folders.put(folder)

        def is_accepted(more, guards):
            """Tell whether const at these offsets changes nothing for the compiler."""
            files = project.list_compiled(set(path for path, _ in more))
            if not files or set(files) & set(refused):
                return False
            return all(not messages - before[file][0] for file, (messages, _) in compile_with(more, guards, files).items())

        refused, before = [], {}
        with concurrent.futures.ThreadPoolExecutor(jobs) as executor:
            sources = project.list_sources()
            for messages in executor.map(lambda file: compile_with([], [], [file]), sources):
                before.update(messages)
            refused += [file for file, (_, has_error) in before.items() if has_error]

            # one const can make another possible, so the rest is tried again after every find
            places = [place for place in places if place.path not in refused]
            while places:
                answers = list(executor.map(lambda place: is_accepted(place.offsets, place.guards), places))
                accepted = [place for place, answer in zip(places, answers) if answer]
                together = [offset for place in accepted for offset in place.offsets]
                if accepted and not is_accepted(together, []):
                    accepted, together = accepted[:1], accepted[0].offsets
                if not accepted:
                    break
                offsets += together
                found += accepted
                places = [place for place in places if place not in accepted]
    return found, refused


def get_key(project, compiler, is_free):
    """Return a text that is different when a file, the compiler or this check is different."""
    digest = hashlib.sha256()
    shared = style_c.find_shared_folder(compiler.root)
    headers = [name for name in sorted(os.listdir(shared)) if name.endswith('.h')] if os.path.isdir(shared) else []
    for path in [__file__, style_c.__file__] + [os.path.join(shared, name) for name in headers]:
        with open(path, 'rb') as file:
            digest.update(file.read() + b'\0')
    texts = [compiler.version] + compiler.warnings
    for file, source in project.sources.items():
        texts += [file, source.text]
        texts += [rule for rule in style_c.CONST_RULES if is_free('%s/%s' % (project.path, file), rule)]
    for text in texts:
        digest.update(text.encode('utf-8', 'replace') + b'\0')
    return digest.hexdigest()


def find_compiler():
    """Return the GCC of this computer, CC may name another one, None without one."""
    return shutil.which(os.environ.get('CC') or 'gcc')


def check(root, paths, compiler_name, jobs, is_free):
    """Check the projects of some C files, return the findings as (path, line, rule, message).

    is_free tells whether an exception frees a path from a rule.
    A file that the compiler does not accept is only named: tools/build.py shows why.
    """
    compiler, findings = Compiler(root, compiler_name), []
    cache_path, cache = os.path.join(root, CACHE_FILE), {}
    if os.path.isfile(cache_path):
        with open(cache_path, encoding='utf-8') as file:
            try:
                cache = json.load(file)
            except ValueError:
                cache = {}
    for path in sorted(set('/'.join(path.split('/')[:2]) for path in paths if path.count('/') >= 2)):
        project = Project(root, path)
        key = get_key(project, compiler, is_free)
        if cache.get(path, [''])[0] != key:
            found, refused = find_places(project, compiler, jobs, is_free)
            cache[path] = [key, [(place.path, place.number, place.rule, place.message) for place in found], [
                file for file in refused if not re.search(style_c.PLATFORM_SOURCES, '%s/%s' % (path, file))]]
            os.makedirs(os.path.dirname(cache_path), exist_ok=True)
            with open(cache_path, 'w', encoding='utf-8') as file:
                json.dump(cache, file)
        findings += [('%s/%s' % (path, file), number, rule, message) for file, number, rule, message in cache[path][1]]
        for file in cache[path][2]:
            print('%s/%s: const is not checked, because the compiler stops here' % (path, file))
    return [finding for finding in findings if finding[0] in paths]
