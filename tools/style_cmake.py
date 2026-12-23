"""Format the CMake files and check them against the rules of docs/STYLE-CMAKE.md, used by check_style.py."""

import difflib
import os
import re

RULES = ('M-101', 'M-102', 'M-103', 'M-104', 'M-201', 'M-202', 'M-203', 'M-204', 'M-205', 'M-206', 'M-301', 'M-302', 'M-303',
         'M-304', 'M-305', 'M-306', 'M-308', 'M-401', 'M-402', 'M-403', 'M-602', 'M-603', 'M-604')

# commands that open and close a block, and the ones that do both
OPENING = ('if', 'foreach', 'while', 'function', 'macro', 'block')
CLOSING = ('endif', 'endforeach', 'endwhile', 'endfunction', 'endmacro', 'endblock')
MIDDLE = ('else', 'elseif')

# commands with a blank before the bracket
SPACED = ('if', 'elseif', 'foreach', 'while')

# commands that change a whole folder
FOLDER_COMMANDS = ('include_directories', 'link_libraries', 'link_directories', 'add_definitions', 'add_compile_definitions',
                   'add_link_options')

# the one line for a whole folder: the warnings of the course, for the programs and the tests alike
WARNINGS = ['-pedantic-errors', '-Wall', '-Wextra', '-g', '-Werror=return-type']

# file with the strict warnings, which a larger project has in its own file: those of all compilers and those of GCC
STRICT_WARNINGS_FILE = 'tools/strict_warnings.cmake'

# flags of each build type in a larger project
BUILD_TYPES = (('Debug', ['-g', '-O0']), ('Release', ['-O2']))

# the one line that parts the settings of a person from the rest, with a line of # above and below it
BANNER = '# DO NOT EDIT BELOW #'

# folder with the tools that the learners write and every project may use
SHARED_FOLDER = re.compile(r'^lectures/[0-9]{3}_common$')

KEYWORDS = ('PUBLIC', 'PRIVATE', 'INTERFACE')

# the three lines that set the language
LANGUAGE = (('CMAKE_C_STANDARD', '99'), ('CMAKE_C_STANDARD_REQUIRED', 'ON'), ('CMAKE_C_EXTENSIONS', 'OFF'))

# one piece of a CMake file: comment, bracket argument, quoted argument, bracket, line end, blanks or a word
PIECE = re.compile(r'#\[(?P<c>=*)\[.*?\](?P=c)\]|#[^\n]*|\[(?P<b>=*)\[.*?\](?P=b)\]|"(?:\\.|[^"\\])*"|[()]|\n|[ \t]+|'
                   r'(?:\\.|\$\{[^}\n]*\}|[^\s()"#\\]|\\$)+|.', re.DOTALL)


class Command:
    """One command with its line and its arguments, each argument with its own line."""

    def __init__(self, name, line):
        self.name = name
        self.line = line
        self.last_line = line
        self.arguments = []

    def get_words(self):
        """Return the arguments without their lines and quotes."""
        return [text.strip('"') for text, _ in self.arguments]


def read_commands(text):
    """Return the commands of a CMake file and, for every line, how it starts.

    The start of a line is (depth of the open brackets, True inside a text or comment of more than one line).
    """
    commands, starts = [], [(0, False)]
    line, depth, name, command = 1, 0, None, None
    for match in PIECE.finditer(text):
        piece = match.group(0)
        if piece == '\n':
            line += 1
            starts.append((depth, False))
        elif piece == '(':
            if depth == 0 and name is not None:
                command = Command(name[0].lower(), name[1])
                commands.append(command)
            elif command is not None:
                command.arguments.append((piece, line))
            depth += 1
        elif piece == ')':
            depth = max(0, depth - 1)
            if depth == 0 and command is not None:
                command.last_line = line
                command = None
            elif command is not None:
                command.arguments.append((piece, line))
        elif not piece.strip():
            continue
        else:
            if not piece.startswith('#'):
                if depth == 0:
                    name = (piece, line)
                elif command is not None:
                    command.arguments.append((piece, line))
            starts += [(depth, True)] * piece.count('\n')
            line += piece.count('\n')
    return commands, starts


def clear_condition(content):
    """Return an else or endif line without the condition between its brackets."""
    depth = 0
    for index, character in enumerate(content):
        depth += {'(': 1, ')': -1}.get(character, 0)
        if character == ')' and depth == 0:
            return content[:content.index('(')] + '()' + content[index + 1:]
    return content


def format_text(text):
    """Return a CMake file in the layout of the style."""
    text = text.replace('\r\n', '\n')
    _, starts = read_commands(text)
    output, level, shift, command_indent = [], 0, 0, 0
    for line, (depth, is_inside), (_, is_open) in zip(text.split('\n'), starts, starts[1:] + [(0, False)]):
        if is_inside:
            output.append(line)
            continue

        # the blanks inside a text belong to it
        content = line.lstrip() if is_open else line.strip()
        if '"' not in content and not is_open:
            content = content.replace('\t', '    ')
        if content == '':
            if output and output[-1] != '':
                output.append('')
            continue
        indent = len(line.expandtabs(4)) - len(line.expandtabs(4).lstrip())
        if depth == 0:
            match = re.match(r'^(\w+)\s*\(\s*(.*)$', content, re.DOTALL)
            if match:
                name = match.group(1).lower()
                if name in CLOSING + MIDDLE:
                    level = max(0, level - 1)
                command_indent = 4 * level
                shift = command_indent - indent
                content = name + (' (' if name in SPACED else '(') + match.group(2)
                if name in CLOSING + ('else',):
                    content = clear_condition(content)
                if name in OPENING + MIDDLE:
                    level += 1
            output.append(' ' * (4 * level if not match else command_indent) + content)
        elif content.startswith(')'):
            output.append(' ' * (command_indent + 4 * (depth - 1)) + content)
        else:
            output.append(' ' * max(command_indent + 4, indent + shift) + content)

    # the last line ends
    while output and output[-1] == '':
        output.pop()
    return '\n'.join(output) + '\n'


def check_layout(text, add):
    """Compare a file with the output of the formatter."""
    if '\r' in text:
        add(text[:text.index('\r')].count('\n') + 1, 'M-102', 'line ends with CR LF')
        text = text.replace('\r\n', '\n')
    if not text.endswith('\n'):
        add(text.count('\n') + 1, 'M-102', 'the last line has no end')
        text += '\n'
    lines = text.split('\n')
    changes = difflib.SequenceMatcher(None, lines, format_text(text).split('\n'), autojunk=False).get_opcodes()
    for kind, first, last, _, _ in changes:
        if kind != 'equal':
            add(first + 1, 'M-101', 'layout differs from the formatter in %d lines' % max(1, last - first))


def list_banner(lines):
    """Return the numbers of the three lines of the banner."""
    places = [number for number, line in enumerate(lines, 1) if line == BANNER]
    if not places or not 1 < places[0] < len(lines) or any(
            not re.match(r'^#{%d}$' % len(BANNER), lines[number - 1]) for number in (places[0] - 1, places[0] + 1)):
        return ()
    return range(places[0] - 1, places[0] + 2)


def check_comments(text, add):
    """Check the comment line of every block."""
    _, starts = read_commands(text)
    lines = text.split('\n')
    banner = list_banner(lines)
    for number, line in enumerate(lines, 1):
        content = line.strip()
        previous = lines[number - 2].strip() if number > 1 else ''
        if starts[number - 1][1] or content == '' or number in banner:
            continue
        if not content.startswith('#'):
            if previous == '' and starts[number - 1][0] == 0:
                add(number, 'M-103', 'block without a comment line')
            continue
        words = content.lstrip('#').strip()
        if previous.startswith('#'):
            add(number, 'M-103', 'comment has more than one line')
        if re.match(r'^[A-Z][a-z]+\b', words):
            add(number, 'M-103', 'comment starts with a capital letter')
        elif not re.search(r'[a-z]', words):
            add(number, 'M-103', 'comment without a word in lower case')
        if words.endswith('.'):
            add(number, 'M-103', 'comment ends with a full stop')


def check_project(commands, path, add):
    """Check the start of the CMakeLists.txt in the folder of a project."""
    names = [command.name for command in commands]
    first = commands[0] if commands else Command('', 1)
    if first.name != 'cmake_minimum_required' or first.get_words()[:2] != ['VERSION', '3.16']:
        add(first.line, 'M-201', 'the first command is not cmake_minimum_required(VERSION 3.16)')
    if 'project' not in names:
        add(1, 'M-201', 'there is no project()')
        return
    project = commands[names.index('project')]
    if not re.match(r'^[a-z][a-z0-9_]*$', (project.get_words() + [''])[0]):
        add(project.line, 'M-202', 'the name of the project is not in lower case with _ between its words')

    # language, without it CMake wants a C++ compiler too
    if project.get_words()[-2:] != ['LANGUAGES', 'C']:
        add(project.line, 'M-202', 'the project does not end with LANGUAGES C')
    settings = [tuple(command.get_words()[:2]) for command in commands if command.name == 'set']
    for setting in LANGUAGE:
        if setting not in settings:
            add(project.line, 'M-203', 'set(%s %s) is missing' % setting)


def check_tests(root, folder, commands, add):
    """Check that every test of a project is built and run."""
    names = sorted(name for name in os.listdir(os.path.join(root, folder)) if re.match(r'^test_.*\.c$', name))
    tests = os.path.join(root, folder, 'tests')
    if os.path.isdir(tests):
        names += sorted('tests/' + name for name in os.listdir(tests) if name.endswith('.c'))
    words = [re.sub(r'^\$\{CMAKE_CURRENT_(SOURCE|LIST)_DIR\}/', '', word) for command in commands
             for word in command.get_words()]
    for name in names:
        if name not in words:
            add(1, 'M-403', '%s is in no test program' % name)

    # what several tests need is no test program
    names = [name for name in names if os.path.basename(name) != 'test_Helpers.c']

    # the calls of a function stand here already as what they do
    runs = [command for command in commands if command.name == 'add_test']
    if names and not runs:
        add(1, 'M-403', 'there is no add_test')
    elif len(runs) < len(names) and not any(command.name == 'foreach' for command in commands):
        add(runs[0].line, 'M-403', '%d add_test for %d test programs' % (len(runs), len(names)))


def expand(commands):
    """Return the commands with the calls of the project's own functions replaced by what they do."""
    functions, result, inside = {}, [], None
    for command in commands:
        if command.name == 'function':
            inside = command.get_words()
            functions[inside[0].lower()] = (inside[1:], [])
        elif command.name == 'endfunction':
            inside = None
        elif inside is not None:
            functions[inside[0].lower()][1].append(command)
        elif command.name in functions:
            parameters, body = functions[command.name]
            values = dict(zip(parameters, command.get_words()))
            for inner in body:
                copy = Command(inner.name, command.line)
                copy.last_line = command.last_line
                for text, _ in inner.arguments:
                    for name, value in values.items():
                        text = text.replace('${%s}' % name, value)
                    copy.arguments.append((text, command.line))
                result.append(copy)
        else:
            result.append(command)
    return result


def check_repeats(commands, expanded, is_large, add):
    """Check that tests come from a function when there are several, in a larger project always, and that this one lists a source only once."""
    depth, runs = 0, []
    for command in commands:
        depth += {'function': 1, 'foreach': 1, 'endfunction': -1, 'endforeach': -1}.get(command.name, 0)
        if command.name == 'add_test' and depth == 0:
            runs.append(command)
    if len(runs) > 1:
        add(runs[1].line, 'M-308', 'several add_test, a function adds one test')
    for command in commands if is_large and len(runs) == 1 else ():
        if command.name == 'target_link_libraries' and command.get_words()[:1] == runs[0].get_words()[1:2]:
            add(runs[0].line, 'M-308', 'add_test by hand in a larger project, the function add_unit_test adds every test')
    targets = {}
    for command in expanded if is_large else ():
        if command.name in ('add_executable', 'add_library'):
            words = command.get_words()
            for word in words[1:]:
                if word.endswith('.c') and targets.setdefault(word, words[0]) != words[0]:
                    add(command.line, 'M-308', '%s stands in two targets, a library gives it to both' % word)


def check_files(root, folder, command, add):
    """Check that a header stands beside its source, and that several sources stand on lines of their own."""
    files = [(word.strip('"'), line) for word, line in command.arguments[1:]]
    sources = [(word, line) for word, line in files if word.endswith('.c')]
    for word, line in sources:
        flat = re.sub(r'\.c$', '.h', word)
        header = next((path for path in (flat, re.sub(r'(^|/)src/', r'\1include/', flat))
                       if '${' not in path and os.path.isfile(os.path.join(root, folder, path))), None)
        place = files.index((word, line))
        if header is not None and (place == 0 or files[place - 1] != (header, line)):
            add(line, 'M-306', '%s does not stand on the line of its source %s' % (header, word))
    lines = [line for _, line in sources]
    if len(sources) > 1 and (len(set(lines)) != len(lines) or command.line in lines or command.last_line in lines):
        add(command.line, 'M-104', 'not every source has a line of its own')


def read_strict_warnings(root):
    """Return the two lists of strict warnings: those of all compilers and those that only GCC knows."""
    path = os.path.join(root, STRICT_WARNINGS_FILE)
    if not os.path.isfile(path):
        return [], []
    with open(path, encoding='utf-8') as file:
        commands, _ = read_commands(file.read())
    lists = [[word for word in command.get_words() if word.startswith('-')] for command in commands
             if command.name in ('set', 'list') and 'COURSE_WARNINGS' in command.get_words()]
    return tuple((lists + [[], []])[:2])


def check_larger(root, folder, commands, expanded, add):
    """Check what only a larger project has: strict warnings, the flags of the build types and the status lines."""
    options = [command.get_words() for command in commands if command.name == 'add_compile_options']
    if any(warnings not in options for warnings in read_strict_warnings(root)):
        add(1, 'M-205', 'a larger project has the strict warnings of %s in its own file' % STRICT_WARNINGS_FILE)
    conditions = [' '.join(command.get_words()) for command in commands if command.name in ('if', 'elseif')]
    for name, flags in BUILD_TYPES:
        if 'CMAKE_BUILD_TYPE STREQUAL ' + name not in conditions or flags not in options:
            add(1, 'M-602', 'the flags %s of the build type %s are missing' % (' '.join(flags), name))
    last = [command.get_words() for command in commands[-2:]]
    for name, words in zip(('PROJECT_NAME', 'PROJECT_VERSION'), (last + [[], []])[:2]):
        if words[:1] != ['STATUS'] or '${%s}' % name not in ' '.join(words):
            add(commands[-1].line, 'M-604', 'the file does not end with the status lines of its name and version')
            break
    listed = [word for command in expanded if command.name in ('add_executable', 'add_library') for word in command.get_words()]
    for name in sorted(os.listdir(os.path.join(root, folder, 'include'))):
        if name.endswith('.h') and 'include/' + name not in listed:
            add(1, 'M-306', 'include/%s stands in no target' % name)


def check_math(root, folder, commands, add):
    """Check that a project with math.h links the library m, which some compilers need and others do not miss."""
    linked = any('m' in command.get_words() for command in commands if command.name == 'target_link_libraries')
    for base, _, names in os.walk(os.path.join(root, folder)):
        for name in sorted(name for name in names if name.endswith(('.c', '.h'))):
            with open(os.path.join(base, name), encoding='utf-8', errors='replace') as file:
                if not linked and re.search(r'(?m)^\s*#\s*include <(math|tgmath|complex)\.h>', file.read()):
                    add(1, 'M-402', '%s needs the library m' % name)


def check_paths(command, path, add):
    """Check that a project takes no file of another project."""
    parts = path.split('/')
    for word, line in command.arguments:
        word = re.sub(r'^\$\{(CMAKE_CURRENT_SOURCE_DIR|CMAKE_CURRENT_LIST_DIR)\}/', '', word.strip('"'))
        target = os.path.normpath(os.path.join(os.path.dirname(path), word)).split(os.sep)
        if ('..' in word and target[0] in ('lectures', 'case-studies') and target[:2] != parts[:2]
                and not SHARED_FOLDER.match('/'.join(target[:2]))):
            add(line, 'C-201', 'path into another project')


def check_target_name(command, is_large, add):
    """Check the name of a target: it starts with the project, only a program of a small example is named after its file."""
    words = command.get_words()
    names = ['${PROJECT_NAME}']
    if command.name == 'add_executable' and not is_large:
        names += [os.path.basename(word)[:-2] for word in words[1:] if re.match(r'^(tests/)?[a-z]\w*\.c$', word)]
    if words and words[0] not in names and not words[0].startswith('${PROJECT_NAME}_'):
        add(command.line, 'M-301', 'the target %s does not start with ${PROJECT_NAME}%s' % (
            words[0], '' if is_large else ', and it has not the name of its file'))


def check_command(command, name, is_large, strict, add):
    """Check one command."""
    words = command.get_words()
    first = words[0] if words else ''
    if command.name in FOLDER_COMMANDS:
        add(command.line, 'M-302', '%s() changes a whole folder' % command.name)
    if command.name == 'set' and first == 'CMAKE_BUILD_TYPE':
        add(command.line, 'M-204', 'the file sets the build type')
    if command.name in ('set', 'string', 'list') and re.search(r'\bCMAKE_C(XX)?_FLAGS', ' '.join(words)):
        add(command.line, 'M-204', 'the file sets the compiler flags of everything')
    allowed = list(strict) + [flags for _, flags in BUILD_TYPES] if is_large else [WARNINGS]
    if command.name == 'add_compile_options' and words not in allowed:
        add(command.line, 'M-205', 'not the warnings of the course')
    for word, line in command.arguments if command.name != 'add_compile_options' else ():
        if re.search(r'(^|[\s":>;])-W[a-z]', word):
            add(line, 'M-205', 'warning flag in the file')
        if re.search(r'(^|[\s":>;])-O[0-3sg]\b', word):
            add(line, 'M-204', 'optimizer flag in the file')
    if command.name == 'option' and name and not re.match(r'^(%s|\$\{PROJECT_NAME\})_BUILD_[A-Z][A-Z0-9_]*$' % name.upper(), first):
        add(command.line, 'M-206', 'the option is not %s_BUILD_TESTS or %s_BUILD_NAME' % (name.upper(), name.upper()))
    if command.name == 'target_compile_definitions' and first != '${PROJECT_NAME}_settings':
        add(command.line, 'M-603', 'a value that does not go through ${PROJECT_NAME}_settings')

    # targets
    if command.name in ('add_library', 'add_executable', 'add_custom_target'):
        check_target_name(command, is_large, add)
    if command.name == 'add_library' and words[1:2] and words[1] in ('STATIC', 'SHARED', 'MODULE', 'OBJECT'):
        add(command.line, 'M-305', 'the type of the library is written')
    if command.name == 'target_link_libraries':
        lines = [line for word, line in command.arguments[1:] if word not in KEYWORDS]
        if not any(word in KEYWORDS for word in words):
            add(command.line, 'M-303', 'target_link_libraries without a keyword')
        if 'PUBLIC' in words:
            add(command.line, 'M-303', 'PUBLIC in target_link_libraries')
        if len(set(lines)) != len(lines) or command.line in lines or command.last_line in lines:
            add(command.line, 'M-303', 'not every library has a line of its own')
    if command.name == 'file' and first in ('GLOB', 'GLOB_RECURSE'):
        add(command.line, 'M-304', 'file(GLOB)')
    if command.name == 'set' and re.search(r'(SOURCES|SRCS|HEADERS|FILES)$', first, re.IGNORECASE):
        add(command.line, 'M-304', 'variable for a list of files')

    # dependencies
    if re.match(r'^(fetchcontent|externalproject)_', command.name) or (
            command.name == 'include' and first in ('FetchContent', 'ExternalProject')):
        add(command.line, 'M-401', 'download while CMake runs')


def check(root, path, fix):
    """Check one CMake file, return the findings as (path, line, rule, message)."""
    findings = []

    def add(number, rule, message):
        findings.append((path, number, rule, message))

    full_path = os.path.join(root, path)
    with open(full_path, encoding='utf-8', errors='surrogateescape', newline='') as file:
        text = file.read()
    if fix and format_text(text) != text:
        text = format_text(text)
        with open(full_path, 'w', encoding='utf-8', errors='surrogateescape', newline='') as file:
            file.write(text)
    check_layout(text, add)
    text = text.replace('\r\n', '\n')
    check_comments(text, add)
    commands, _ = read_commands(text)

    # the shared files are toolchains and helpers, only the projects follow the rules about targets
    parts = path.split('/')
    if parts[0] not in ('lectures', 'case-studies'):
        return findings
    folder = '/'.join(parts[:2])
    is_large = os.path.isdir(os.path.join(root, folder, 'include'))
    expanded = expand(commands)
    if len(parts) == 3 and parts[2] == 'CMakeLists.txt':
        check_project(commands, path, add)
        check_tests(root, folder, expanded, add)
        check_math(root, folder, commands, add)
        check_repeats(commands, expanded, is_large, add)
        if is_large and commands:
            check_larger(root, folder, commands, expanded, add)
    name = next((command.get_words()[0] for command in commands if command.name == 'project' and command.get_words()), '')
    strict = read_strict_warnings(root)
    for command in commands:
        check_paths(command, path, add)
        check_command(command, name, is_large, strict, add)
        if command.name in ('add_executable', 'add_library'):
            check_files(root, folder, command, add)
    return findings
