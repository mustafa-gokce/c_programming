"""Check the C files against the rules of docs/STYLE-C.md, used by check_style.py."""

import bisect
import difflib
import os
import re
import shutil
import string
import subprocess

# characters of an identifier or a number
IDENTIFIER_CHARACTERS = set(string.ascii_letters + string.digits + '_')

# files with an ending that the course does not use
FOREIGN_ENDINGS = ('.cpp', '.cc', '.cxx', '.hpp', '.hh', '.hxx', '.inc', '.inl')

# headers of the C99 standard library
STANDARD_HEADERS = ('assert', 'complex', 'ctype', 'errno', 'fenv', 'float', 'inttypes', 'iso646', 'limits', 'locale', 'math',
                    'setjmp', 'signal', 'stdarg', 'stdbool', 'stddef', 'stdint', 'stdio', 'stdlib', 'string', 'tgmath',
                    'time', 'wchar', 'wctype')

# comments that steer a tool rather than describe the code
DIRECTIVE_COMMENT = re.compile(r'^\s*(NOLINT|clang-format (on|off))\b')

# a capitalized ordinary word, acronyms, constants and type names stay allowed
CAPITALIZED_WORD = re.compile(r'^[A-Z][a-z]+([\s,.;:]|$)')

# two sentences on one line
TWO_SENTENCES = re.compile(r'[a-z0-9)\]"]\.\s+[A-Z]')

# lines a comment line may follow inside a body: an opening brace, a label or a preprocessor line
OPENING_LINE = re.compile(r'(\{|^\s*(case\b.*|default\s*):|^\s*#.*)$')

# small test header of the course in the shared folder: its functions, counters and macros stand in it
TEST_HEADER = 'testing.h'

# folder with the tools that the learners write and every project may use, it is no project
SHARED_FOLDER = 'examples/common'

# test programs and the test header, in a small example they lie beside main.c
TEST_FILES = r'/tests/|/test_\w+\.c$|/testing\.h$'

# sources of one system only
PLATFORM_SOURCES = r'/src/(posix|windows)/'

# start of a declaration inside a function: the words before the type, the type and the stars
DECLARATION = (r'^\s+(?!return\b|goto\b|else\b|case\b|typedef\b)'
               r'(?:(?:static|const|struct|union|enum|unsigned) )*\w+ \**')

# idioms: rule, message, pattern, scope, view, lines that may hold it, paths that may hold it
# the scopes are all, headers, sources, tests and programs (sources outside tests), the views are code (comments and
# texts blanked) and line (the line as it is)
IDIOMS = (
    ('C-208', '#ifdef or #if !defined', r'^\s*#\s*(ifdef|if\s*!\s*defined)', 'all', 'line', None, None),
    ('C-210', 'header that is not in the C99 standard library', r'^\s*#\s*include <', 'all', 'line',
     r'<(%s)\.h>' % '|'.join(STANDARD_HEADERS), PLATFORM_SOURCES),
    ('C-210', 'code for one system',
     r'\b(_WIN32|_WIN64|__linux__|__unix__|__APPLE__|__MINGW32__|_GNU_SOURCE|_POSIX_C_SOURCE)\b', 'all', 'code', None,
     PLATFORM_SOURCES),
    ('C-211', 'main is not written as in the style', r'\bmain\(', 'all', 'code',
     r'^int main\((void|int argc, char \*argv\[\])\)', None),
    ('C-303', 'extern outside a header', r'\bextern\b', 'sources', 'code', None, None),
    ('C-303', 'extern without the size of the array', r'\bextern\b.*\[\]', 'headers', 'code', None, None),
    ('C-305', 'const pointer', r'\* ?const\b', 'all', 'code', None, None),
    ('C-401', 'typedef of something that is no function', r'\btypedef\b', 'all', 'code',
     r'typedef [\w *]+\(\*\w+Function\)\(', None),
    ('C-405', 'cast of new memory', r'\([\w ]+\*+\) ?(malloc|calloc|realloc)\(', 'all', 'code', None, None),
    ('C-405', 'size from a type', r'\b(malloc|calloc|realloc)\(.*\bsizeof\((struct|union|enum|char|int|double|float|'
     r'bool|size_t|u?int[0-9]+_t|unsigned|long|short)\b', 'all', 'code', None, None),
    ('C-406', 'the old pointer takes the result of realloc', r'(?<![\w.>])([\w.>\[\]-]+) = .*\brealloc\(\1,', 'all', 'code',
     None, None),
    ('C-505', 'warning switched off', r'NOLINTNEXTLINE|NOLINTBEGIN|NOLINT\(|cppcheck-suppress|#\s*pragma \w+ diagnostic',
     'all', 'line', None, None),
    ('C-601', 'U after a number that is not shifted', r'(?<![\w.])(0x[0-9A-F]+|[0-9]+)([uU](?! <<)|u)', 'all', 'code',
     None, None),
    ('C-601', 'lower-case hex digit', r'\b0x[0-9A-Fa-f]*[a-f]', 'all', 'code', None, None),
    ('C-602', 'result of a function cast to void', r'\(void\)\s*[\w.>-]+\(', 'all', 'code', None, None),
    ('C-603', 'index++ or index += 1', r'[\w\])](\+\+|--)(?!\w)|[+-]= 1;', 'all', 'code', None, None),
    ('C-605', 'array whose length is a variable', DECLARATION + r'\w+(\[\w*\])*\[(?!sizeof)[^\]]*\b[a-z]\w*[^\]]*\]', 'all',
     'code', None, None),
    ('C-605', 'alloca', r'\balloca\(', 'all', 'code', None, None),
    ('C-608', 'two declarations on one line', DECLARATION + r'\w+(\[[^\]]*\])*( = [^,({]*)?, \**\w+(\[| =|,|;)', 'all',
     'code', None, None),
    ('C-609', '?: inside ?:', r'\?[^?;]*\?', 'all', 'code', None, None),
    ('C-611', 'number without a name in a comparison', r'(?<![<>-])(==|!=|<=|>=|<|>) -?(?![01]\b(?!\.))[0-9]|'
     r'(\(|&& |\|\| )(?![01]\b(?!\.))[0-9][\w.]* (==|!=|<=|>=|<|>) ', 'all', 'code', None, TEST_FILES),
    ('C-611', 'length of an array without a name', r'^\s*(?!return\b|case\b)(\w+ )+\**\w+(\[\w*\])*\[(?![01]\])[0-9]+\]', 'all',
     'code', None, TEST_FILES),
    ('C-612', 'goto', r'\bgoto\b', 'all', 'code', None, None),
    ('C-613', 'comparison with true or false', r'[=!]= (true|false)\b|\b(true|false) [=!]=', 'all', 'code', None, None),
    ('C-613', 'result of a comparison that is not compared with 0',
     r'!(strcmp|strncmp|memcmp)\(|\b(if|while) \((strcmp|strncmp|memcmp)\((?:[^()]|\([^()]*\))*\)\) \{', 'all', 'code',
     None, None),
    ('C-701', 'index that is not declared in the for', r'\bfor \((;|\**\w+ = )', 'all', 'code', None, None),
    ('C-703', 'loop that ends with feof', r'\bwhile \(.*\bfeof\(', 'all', 'code', None, None),
    ('C-801', 'abbreviated name', r'(?<![.>])\b(msg|buf|len|idx|cnt|ptr|tmp|str|num|arr)([A-Z]\w*)?\b|'
     r'[a-z](Msg|Buf|Len|Idx|Cnt|Ptr|Tmp|Str|Num|Arr)\b', 'all', 'code', None, None),
    ('C-801', 'name of one letter', r'\b(?!(?:return|else|case|goto)\b)[a-z]\w* \**[a-z]( = |[\[;,)])', 'all', 'code', None,
     None),
    ('C-802', 'MAX or MIN in a name', r'\b(MAX|MIN)_|\b(max|min)[A-Z]', 'all', 'code', None, None),
    ('C-803', 'unit in a name', r'\b[a-z]\w*(Ms|Msec|Millis)\b(?!\()|\b[A-Z][A-Z0-9_]*_MS\b', 'all', 'code', None,
     None),
    ('C-804', 'question that starts with has or can', r'\bbool (has|can)[A-Z]\w*\(', 'all', 'code', None, None),
    ('C-805', 'lookup with find or By', r'\bfind[A-Z]\w*\(|\bget\w*By[A-Z]\w*\(', 'all', 'code', None, None),
    ('C-806', 'unsigned, long or short', r'\b(unsigned(?! (?:char|int)\b)|(?<!long )long(?! long\b)|short)\b', 'all', 'code',
     r'\blong \w+ = (strtol|ftell)\(', None),
    ('C-806', 'yes or no that is not bool, true or false', r'\b(_Bool|BOOL|TRUE|FALSE)\b|'
     r'\b(int|char) \w+ = (true|false);', 'all', 'code', None, None),
    ('C-807', 'name with the letter A or B', r'\b[a-z][a-zA-Z]*[a-z][AB]\b', 'all', 'code', None, None),
    ('C-808', 'struct, union or enum not in PascalCase', r'\b(struct|union|enum) (?!(tm|lconv)\b)([a-z]|\w*_)', 'all',
     'code', None, None),
    ('C-808', 'name of a #define not in UPPER_SNAKE', r'^\s*#\s*define (?![A-Z][A-Z0-9_]*\b)', 'all', 'code', None, None),
    ('C-808', 'name with _ that is no constant', r'^(?!\s*#).*(?<!\w)(?!va_|tm_)[a-z][a-z0-9A-Z]*_(?!t\b)\w*(?<!_t)\b',
     'all', 'code', None, None),
    ('C-808', 'variable not in camelCase', DECLARATION + r'[A-Z]\w*(\[[^\]]*\])*( =|;)', 'all', 'code', None, None),
    ('C-902', 'macro with parameters', r'^\s*#\s*define \w+\(', 'all', 'code', None, r'/testing\.h$'),
    ('C-904', 'end of the program outside main', r'\b(exit|_Exit|abort|atexit|setjmp|longjmp)\(', 'all', 'code', None,
     None),
    ('C-906', 'random numbers without a fixed seed', r'\bsrand\(.*\btime\(', 'all', 'code', None, None),
    ('C-907', 'function that does not know the size of its target', r'\b(gets|strcpy|strcat|sprintf|vsprintf)\(', 'all',
     'code', None, None),
    ('C-907', 'scanf of a text without a width', r'\b[fs]?scanf\(.*%(l?s|\[)', 'all', 'line', None, None),
    ('C-908', 'result that nobody checks', r'^\s*(scanf|fscanf|sscanf|fgets|fread)\(', 'all', 'code', None, None),
    ('C-908', 'conversion that cannot report an error', r'\bato(i|l|ll|f)\(', 'all', 'code', None, None),
    ('T-101', 'assert in a test', r'\bassert\(', 'tests', 'code', None, None),
)

# rules that the functions below check
FUNCTION_RULES = ('C-101', 'C-102', 'C-201', 'C-202', 'C-203', 'C-204', 'C-205', 'C-206', 'C-207', 'C-208', 'C-209', 'C-212',
                  'C-301', 'C-302', 'C-303', 'C-304', 'C-309', 'C-402', 'C-403', 'C-404', 'C-407', 'C-408', 'C-501', 'C-502',
                  'C-503', 'C-504', 'C-506', 'C-604', 'C-606', 'C-610', 'C-613', 'C-615', 'C-702', 'C-804', 'C-808', 'C-901',
                  'C-904', 'T-101', 'T-102', 'T-103', 'T-104')

RULES = FUNCTION_RULES + tuple(sorted(set(idiom[0] for idiom in IDIOMS) - set(FUNCTION_RULES)))

# head of a function: type, name and parameters
FUNCTION = re.compile(r'^(?!typedef\b)(?P<type>[\w\s*]*[\s*])(?P<name>\w+)\((?P<parameters>.*)\)$')

# statement that gets memory or a file, or nothing when there is none
ALLOCATION = re.compile(r'\b(malloc|calloc|realloc|fopen|tmpfile)\(')
KEPT_ALLOCATION = re.compile(r'(?<![\w.>])(?P<name>[\w.>\[\]-]+) = (\([\w *]+\) ?)?(malloc|calloc|realloc|fopen|tmpfile)\(')

# words that say who has to free something
OWNERSHIP = re.compile(r'\b(frees?|freed|destroy\w*|closes?|belongs?|owns?)\b', re.IGNORECASE)


# parameter or variable: the words of its type, its stars, its name and the brackets of an array
VARIABLE = re.compile(r'^(?P<type>(?:\w+ )+)(?P<stars>\**)(?P<name>\w+)(?P<brackets>\[.*)?$')

# value that stands alone where a condition is asked for, after ! also before the end of a statement
CONDITION = re.compile(r'(?:(?:\b(?:if|while) \(|&& |\|\| |^\s*for \([^;]*; )\(*(?P<star>\*?)(?P<name>\w+)(?=\)| &&| \|\||;)|'
                       r'(?:= |\breturn )(?P<choice_star>\*?)(?P<choice>\w+)(?= \? )|'
                       r'!(?P<no_star>\*?)(?P<no>\w+)\b(?!\s*[\[(.]|->))')


class Comment:
    """One comment of a source with its position."""

    def __init__(self, kind, start, end, text):
        self.kind = kind
        self.start = start
        self.end = end
        self.text = text
        self.first_line = 0
        self.last_line = 0
        self.alone = False


def blank(characters, start, end):
    """Replace the characters of a range by spaces, line ends stay."""
    for index in range(start, end):
        if characters[index] != '\n':
            characters[index] = ' '


def find_quoted_end(text, index, quote):
    """Return the index after the closing quote of a literal that starts at index."""
    position = index + 1
    while position < len(text):
        character = text[position]
        if character == '\\':
            position += 2
            continue
        if character == quote:
            return position + 1
        if character == '\n':
            return position
        position += 1
    return len(text)


def scan_source(text):
    """Return the code view of a source, with comments and literal contents blanked, and its comments."""
    characters = list(text)
    comments = []
    index = 0
    while index < len(text):
        # line comment
        if text.startswith('//', index):
            end = text.find('\n', index)
            end = len(text) if end < 0 else end
            comments.append(Comment('line', index, end, text[index + 2:end]))
            blank(characters, index, end)
            index = end
            continue

        # block comment
        if text.startswith('/*', index):
            end = text.find('*/', index + 2)
            end = len(text) if end < 0 else end + 2
            comments.append(Comment('block', index, end, text[index:end]))
            blank(characters, index, end)
            index = end
            continue

        # string and character literals, a quote after a digit separates digits
        character = text[index]
        if character == '"':
            end = find_quoted_end(text, index, '"')
            blank(characters, index + 1, end - 1)
            index = end
            continue
        if character == '\'' and (index == 0 or text[index - 1] not in IDENTIFIER_CHARACTERS):
            end = find_quoted_end(text, index, '\'')
            blank(characters, index + 1, end - 1)
            index = end
            continue
        index += 1
    return ''.join(characters), comments


class Source:
    """One C source with its lines, its code view and its comments."""

    def __init__(self, path, relative_path):
        with open(path, encoding='utf-8', errors='replace', newline='') as source:
            original_text = source.read()
        self.carriage_return_lines = [number for number, line in enumerate(original_text.split('\n'), 1)
                                      if '\r' in line]
        self.text = original_text.replace('\r\n', '\n')
        self.relative_path = relative_path
        self.lines = self.text.split('\n')
        code, self.comments = scan_source(self.text)
        self.code_lines = code.split('\n')
        line_starts = [0] + [match.end() for match in re.finditer('\n', self.text)]
        for comment in self.comments:
            comment.first_line = bisect.bisect_right(line_starts, comment.start)
            comment.last_line = bisect.bisect_right(line_starts, max(comment.start, comment.end - 1))
            comment.alone = self.code_lines[comment.first_line - 1].strip() == ''

    def get_line(self, number):
        """Return a line by its number, an empty text outside the file."""
        if number < 1 or number > len(self.lines):
            return ''
        return self.lines[number - 1]

    def get_code_line(self, number):
        """Return the code view of a line by its number, an empty text outside the file."""
        if number < 1 or number > len(self.code_lines):
            return ''
        return self.code_lines[number - 1]


class Item:
    """One declaration or definition outside the functions: its head, its lines and its body."""

    def __init__(self, first_line):
        self.head = ''
        self.first_line = first_line
        self.body_line = 0
        self.last_line = 0
        self.body = ''

    def get_function(self):
        """Return the match of a function with its type, name and parameters, None for another item."""
        return None if '=' in self.head else FUNCTION.match(self.get_head())

    def get_head(self):
        """Return the head on one line."""
        return ' '.join(self.head.split())

    def is_type(self):
        """Tell whether the item only declares or defines a type."""
        return bool(re.match(r'^(typedef\b.*|(struct|union|enum)( \w+)?)$', self.get_head()))


def read_items(source):
    """Return the items of a source in their order."""
    items, item, depth, is_directive = [], None, 0, False
    for number, line in enumerate(source.code_lines, 1):
        # a preprocessor line is no item, also when it goes on after a backslash
        if is_directive or line.lstrip().startswith('#'):
            is_directive = line.rstrip().endswith('\\')
            continue
        for character in line + '\n':
            if item is None:
                if character.isspace():
                    continue
                item = Item(number)
            if depth == 0 and character == ';':
                item.last_line = number
            elif character == '{':
                item.body_line = item.body_line or number
                depth += 1
            elif character == '}':
                depth -= 1
                if depth <= 0 and item.get_function() is not None:
                    item.last_line = number
            if item.last_line:
                items.append(item)
                item, depth = None, 0
            elif item.body_line:
                item.body += character
            else:
                item.head += character
    return items


def find_formatter():
    """Return the clang-format 18 of this computer, None without one."""
    for name in (os.environ.get('CLANG_FORMAT'), 'clang-format-18', 'clang-format'):
        path = shutil.which(name) if name else None
        if path is None:
            continue
        version = subprocess.run([path, '--version'], stdout=subprocess.PIPE, universal_newlines=True, check=False).stdout
        if re.search(r'version 18\.', version):
            return path
    return None


def split_project(path):
    """Return the name of the project without its number, and the path inside the project."""
    parts = path.split('/')
    return re.sub(r'^[0-9]+_', '', parts[1]) if len(parts) > 2 else '', '/'.join(parts[2:])


def get_upper_snake(name):
    """Return a PascalCase name in UPPER_SNAKE."""
    return re.sub(r'(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])', '_', name).upper()


def is_test_file(path):
    """Tell whether a file belongs to the tests of a project."""
    return re.search(TEST_FILES, path) is not None


def is_in_scope(path, scope):
    """Tell whether an idiom concerns a file."""
    is_test = is_test_file(path)
    return {'all': True, 'headers': path.endswith('.h'), 'sources': path.endswith('.c'),
            'tests': is_test and path.endswith('.c'), 'programs': path.endswith('.c') and not is_test}[scope]


def check_layout(root, path, formatter, fix, add):
    """Compare a file with the output of the formatter, or repair it."""
    full_path = os.path.join(root, path)
    command = [formatter, '--style=file:%s' % os.path.join(root, '.clang-format'), full_path]
    if fix:
        subprocess.run(command[:2] + ['-i', full_path], check=True)
        with open(full_path, 'rb') as file:
            data = file.read()
        repaired = data.replace(b'\r\n', b'\n').rstrip(b'\n') + b'\n'
        if repaired != data:
            with open(full_path, 'wb') as file:
                file.write(repaired)
        return
    output = subprocess.run(command, stdout=subprocess.PIPE, check=True).stdout.decode('utf-8', 'replace')
    with open(full_path, encoding='utf-8', errors='replace', newline='') as file:
        lines = file.read().split('\n')
    changes = difflib.SequenceMatcher(None, lines, output.split('\n'), autojunk=False).get_opcodes()
    for kind, first, last, _, _ in changes:
        if kind != 'equal':
            add(first + 1, 'C-101', 'layout differs from the formatter in %d lines' % max(1, last - first))


def check_file(source, add):
    """Check the rules about names, guard and the first lines of a file."""
    project, inner = split_project(source.relative_path)
    folder, name = os.path.split(inner)
    stem = os.path.splitext(name)[0]
    is_header = name.endswith('.h')
    is_flat = folder == '' and not name.startswith('test_') and re.search(
        r'(?m)^\w+ main\(', '\n'.join(source.code_lines)) is None
    is_library = (folder.split('/')[0] in ('include', 'src') or is_flat) and stem != 'main'
    if source.carriage_return_lines:
        add(source.carriage_return_lines[0], 'C-102', 'line ends with CR LF')
    if not source.text.endswith('\n'):
        add(len(source.lines), 'C-102', 'the last line has no end')
    has_start = re.search(r'(?m)^\s*#\s*(ifndef|include)\b', source.text) is not None
    if has_start and source.get_line(1).lstrip().startswith(('//', '/*')):
        add(1, 'C-209', 'file starts with a comment')

    # names of files
    if name == TEST_HEADER:
        if os.path.dirname(source.relative_path) != SHARED_FOLDER:
            add(1, 'T-101', 'the test header is not in %s' % SHARED_FOLDER)
    elif is_library or is_header:
        if not re.match(r'^[A-Z][A-Za-z0-9]*$', stem):
            add(1, 'C-203', 'file name is not in PascalCase')
    elif folder.split('/')[0] == 'tests' or name.startswith('test_'):
        if not re.match(r'^test_[A-Z][A-Za-z0-9]*$', stem):
            add(1, 'C-203', 'test file is not named test_Name.c')
    elif not re.match(r'^[a-z][a-z0-9_]*$', stem):
        add(1, 'C-203', 'program file name is not in lower case')

    # guard and own header
    if is_header:
        guard = 'TESTING_H' if name == TEST_HEADER else '%s_%s_H' % (project.upper(), get_upper_snake(stem))
        last_lines = [line for line in source.lines if line.strip()][-1:]
        if source.lines[:2] != ['#ifndef ' + guard, '#define ' + guard] or last_lines != ['#endif // ' + guard]:
            add(1, 'C-204', 'the include guard is not %s' % guard)
    elif is_library:
        first_line = source.get_line(1)
        own_header = r'^#include "%s%s\.h"$' % ('' if folder == '' else '[^"]*include/', re.escape(stem))
        if not re.match(own_header, first_line) or source.get_line(2) != '':
            add(1, 'C-205', 'the file does not start with its own header and a blank line')


def check_includes(root, source, add):
    """Check that an own header is found from the folder of the file that includes it, in the same project.

    A header of the shared folder is included with its name alone, because the build names that folder.
    """
    folder = os.path.dirname(os.path.join(root, source.relative_path))
    project = os.path.join(root, *source.relative_path.split('/')[:2], '')
    for number, line in enumerate(source.lines, 1):
        match = re.match(r'^\s*#\s*include "([^"]+)"', line)
        if match and '/' not in match.group(1) and os.path.isfile(os.path.join(root, SHARED_FOLDER, match.group(1))):
            continue
        if match and not os.path.isfile(os.path.join(folder, match.group(1))):
            add(number, 'C-207', 'own header without its relative path')
        elif match and not os.path.normpath(os.path.join(folder, match.group(1))).startswith(project):
            add(number, 'C-201', 'header of another project')


def check_undefined_names(source, add):
    """Check that #ifndef is only the guard or the default of a name, which the next line defines."""
    for number, line in enumerate(source.lines, 1):
        match = re.match(r'^\s*#\s*ifndef (\w+)', line)
        if match and not re.match(r'^\s*#\s*define %s\b' % match.group(1), source.get_line(number + 1)):
            add(number, 'C-208', '#ifndef without a #define of the same name below it')


def check_include_order(source, add):
    """Check that the standard library comes first, then the own headers, each as one sorted group."""
    is_own_first = not source.relative_path.endswith('.h') and get_own_header(source) is not None
    groups, previous_line = [], ''
    for number, line in enumerate(source.lines, 1):
        match = re.match(r'^#include ([<"][^>"]+)[>"]', line)
        if match and not (is_own_first and not groups and number == 1):
            if not re.match(r'^#include ', previous_line) or not groups:
                groups.append([])
            groups[-1].append((number, match.group(1)))
        previous_line = line
    kinds = []
    for group in groups:
        names = [name for _, name in group]
        if len(set(name[0] for name in names)) > 1:
            add(group[0][0], 'C-206', 'no blank line between the standard library and the own headers')
        elif names[0][0] in kinds:
            add(group[0][0], 'C-206', 'more than one group of the same kind')
        elif names[0][0] == '<' and '"' in kinds:
            add(group[0][0], 'C-206', 'the standard library comes after the own headers')
        elif names != sorted(names):
            add(group[0][0], 'C-206', 'the group is not sorted')
        kinds += [name[0] for name in names]


def is_declaring_header(path):
    """Tell whether a file is a header that only declares, as every one but the test header."""
    return path.endswith('.h') and os.path.basename(path) != TEST_HEADER


def get_own_header(source):
    """Return the path of the header with the name of a source, as its first line includes it, None without one."""
    stem = os.path.splitext(os.path.basename(source.relative_path))[0]
    match = re.match(r'^#include "((?:[^"]*/)?%s\.h)"$' % re.escape(stem), source.get_line(1))
    return match.group(1) if match else None


def get_comment(source, item):
    """Return the text of the block comment directly above an item, None without one."""
    return next((comment.text for comment in source.comments
                 if comment.kind == 'block' and comment.last_line == item.first_line - 1), None)


def check_functions(source, items, public_names, add):
    """Check the functions: static, declared, commented and with their parameters."""
    is_header = is_declaring_header(source.relative_path)
    is_test = is_test_file(source.relative_path)
    functions = [(item, item.get_function()) for item in items if item.get_function() is not None]
    is_program = any(function.group('name') == 'main' for _, function in functions)
    known = set(public_names)
    for item, function in functions:
        name, result = function.group('name'), function.group('type')
        is_first = name not in known and name != 'main'
        known.add(name)
        if is_header and item.body_line:
            add(item.first_line, 'C-301', 'the header defines a function')
        if not is_header and name != 'main' and name not in public_names and not re.match(r'^static\b', result):
            add(item.first_line, 'C-302', 'function of one file without static')
        if function.group('parameters').strip() == '':
            add(item.first_line, 'C-304', '() instead of (void)')
        if name != 'main' and not re.match(r'^[a-z][A-Za-z0-9]*$', name):
            add(item.first_line, 'C-808', 'function not in camelCase')
        if re.match(r'^is[A-Z]', name) and not re.search(r'\bbool\b', result):
            add(item.first_line, 'C-804', 'question that does not return bool')
        if is_test and re.match(r'^static void $', result) and function.group('parameters') == 'void' and not re.match(
                r'^test[A-Z]', name):
            add(item.first_line, 'T-103', 'test that is not named testName')
        if is_first:
            comment = get_comment(source, item)
            if comment is None:
                add(item.first_line, 'C-309', 'function without a block comment')
            elif '*' in result and 'const' not in result and not OWNERSHIP.search(comment):
                add(item.first_line, 'C-407', 'the comment does not say to whom the memory belongs')

    # what a header creates it also destroys
    names = [function.group('name') for _, function in functions]
    endings = [name[len('destroy'):] for name in names if name.startswith('destroy')]
    for item, function in functions if is_header else ():
        match = re.match(r'^create([A-Z]\w*)$', function.group('name'))
        if match and '*' in function.group('type') and not any(match.group(1).startswith(ending) for ending in endings):
            add(item.first_line, 'C-408', 'create without its destroy')

    # a program: declarations, main, the other functions in the same order; in a test file the tests stand above main
    if is_program and not is_test:
        declared = [function.group('name') for item, function in functions if not item.body_line]
        defined = [function.group('name') for item, function in functions if item.body_line]
        for item, function in functions:
            if item.body_line and function.group('name') not in declared + ['main'] + list(public_names):
                add(item.first_line, 'C-212', 'function that is not declared at the start')
        order = ['main'] + [name for name in declared if name in defined and name != 'main']
        if [name for name in defined if name in order] != order:
            add(1, 'C-212', 'the functions are not defined in the order main, then as declared')
    if re.search(r'/test_[^/]*\.c$', source.relative_path) and not is_program:
        add(1, 'T-102', 'test file without main')
    for item, function in functions:
        if (re.search(r'/test_[^/]*\.c$', source.relative_path) and function.group('name') == 'main' and item.body_line
                and 'return testResult();' not in item.body):
            add(item.first_line, 'T-104', 'main does not end with return testResult();')


def check_variables(source, items, public_names, add):
    """Check the variables outside the functions, the own header of a source may declare one for the whole program."""
    for item in items:
        if item.is_type() or item.get_function() is not None or re.match(r'^(typedef|extern)\b', item.head):
            continue
        if is_declaring_header(source.relative_path):
            add(item.first_line, 'C-301', 'the header defines a variable')
        elif not re.match(r'^static\b', item.head) and get_variable_name(item) not in public_names:
            add(item.first_line, 'C-303', 'variable outside a function without static')


def get_variable_name(item):
    """Return the name of the variable that an item declares or defines, an empty text without one."""
    match = re.search(r'(\w+)(\[[^=]*\])?$', item.get_head().split(' =')[0])
    return match.group(1) if match else ''


def check_types(source, items, add):
    """Check the members of structs and unions and the values of enums."""
    for item in items:
        match = re.match(r'^(?:typedef )?(struct|union|enum)(?: (\w+))?$', item.get_head())
        if match is None or not item.body_line:
            continue
        if match.group(1) != 'enum':
            for number in range(item.body_line, item.last_line):
                if re.match(r'^\s+\S.*;\s*$', source.get_code_line(number)) and '//' not in source.get_line(number):
                    add(number, 'C-402', 'member without a comment')
            continue
        name = match.group(2) or ''
        if not re.match(r'^[A-Z]\w*Type$', name):
            add(item.first_line, 'C-403', 'the name of the enum does not end in Type')
            continue
        prefix = get_upper_snake(name[:-len('Type')]) + '_'
        values = [value.strip() for value in item.body.strip('{} \n').split(',') if value.strip()]
        if not values or not re.match(r'^\w+ = 0$', values[0]):
            add(item.first_line, 'C-403', 'the first value is not = 0')
        if any(not value.startswith(prefix) for value in values):
            add(item.first_line, 'C-403', 'a value does not start with %s' % prefix)


def check_constants(source, items, add):
    """Check where a #define stands and that its value holds together."""
    first_body = min([item.body_line for item in items if item.body_line and item.get_function() is not None]
                     or [len(source.lines) + 1])
    for number, line in enumerate(source.code_lines, 1):
        match = re.match(r'^\s*#\s*define \w+(?!\w|\()(?P<value>.*)$', line)
        if match is None:
            continue
        if number > first_body:
            add(number, 'C-901', '#define below the first function')
        value = match.group('value').strip()
        if re.search(r'^-|[\w)]\s*([-+*/%|&^]|<<|>>)\s*[\w(]', value) and not re.match(r'^\(.*\)$', value):
            add(number, 'C-901', 'calculated value without brackets')


def read_statement(source, number, last_line):
    """Return a statement that starts on a line, up to its end or an opening brace, and the line after it."""
    text = ''
    while number <= last_line:
        text += source.get_code_line(number) + ' '
        number += 1
        if text.count('(') == text.count(')') and re.search(r'[;{}:]\s*$', text):
            break
    return text, number


def check_allocations(source, item, add):
    """Check that new memory and a new file are compared with NULL before anything else happens."""
    number, waiting = item.body_line + 1, []
    while number <= item.last_line:
        if source.get_code_line(number).strip() == '':
            number += 1
            continue
        first_line = number
        text, number = read_statement(source, number, item.last_line)
        if ALLOCATION.search(text):
            match = KEPT_ALLOCATION.search(text)
            if match is None:
                add(first_line, 'C-404', 'the result is not kept in a variable')
            elif not re.search(r'[=!]= NULL\b', text):
                waiting.append((first_line, match.group('name')))
            continue
        for line, name in waiting:
            if not re.search(r'\bif \(.*(?<![\w.>])%s [=!]= NULL\b' % re.escape(name), text):
                add(line, 'C-404', 'the result is not compared with NULL at once')
        waiting = []


def check_conditions(source, item, add):
    """Check that a pointer is compared with NULL and a number with a number, only CHECK_TRUE takes every condition."""
    if os.path.basename(source.relative_path) == TEST_HEADER:
        return
    kinds = {}

    def keep(declaration):
        """Remember what a parameter or a variable is."""
        match = VARIABLE.match(re.sub(r'\b(static|const) ', '', declaration.strip()))
        if match is not None:
            depth = len(match.group('stars')) + bool(match.group('brackets'))
            kinds[match.group('name')] = (depth, re.search(r'\bbool\b', match.group('type')) is not None)

    for parameter in item.get_function().group('parameters').split(','):
        keep(parameter)
    for number in range(item.body_line, item.last_line + 1):
        line = source.get_code_line(number)
        match = re.match(DECLARATION + r'\w+(\[[^=]*\])?(?= =|;)', re.sub(r'^(\s*)for \(', r'\1', line))
        if match is not None:
            keep(match.group(0))
        for match in CONDITION.finditer(line):
            name = match.group('name') or match.group('choice') or match.group('no')
            star = match.group('star') or match.group('choice_star') or match.group('no_star')
            depth, is_bool = kinds.get(name, (0, True))
            if depth > len(star or ''):
                add(number, 'C-613', 'pointer that is not compared with NULL')
            elif not is_bool:
                add(number, 'C-613', 'number that is not compared with a number')
        for match in re.finditer(r'(?<![\w.>*&])(\w+) [=!]= 0(?![\w.])', line):
            if kinds.get(match.group(1), (0, True))[0]:
                add(number, 'C-613', 'pointer that is not compared with NULL')


def check_body(source, item, add):
    """Check the statements of one function."""
    lines = [(number, source.get_code_line(number)) for number in range(item.body_line, item.last_line + 1)]
    lines = [(number, line) for number, line in lines if line.strip() and not line.lstrip().startswith('#')]
    for number, line in lines[1:]:
        if source.get_line(number - 1).strip() == '' and not re.match(r'^\s*(case\b.*|default\s*):', line):
            add(number, 'C-506', 'block without a comment')
    for (number, line), (following_number, following) in zip(lines, lines[1:] + [(0, '')]):
        if re.match(DECLARATION + r'\w+(\[[^\]]*\])*;', line) and not re.search(r'\bva_list\b', line):
            add(number, 'C-604', 'variable without a first value')
        if re.match(r'^\s*(return\b.*|break|continue);\s*$', line) and re.match(r'^\s*\} else\b', following):
            add(following_number, 'C-606', 'else after the function or the loop was left')
        if re.match(r'^\s*(case\b.*|default):\s*$', line) and not re.match(r'^\s*(case\b.*|default):', following):
            add(number, 'C-610', 'case without braces')

        # the statement of if, for, while and else
        if re.match(r'^\s*(\} )?else\b(?! \{| if \()', line):
            add(number, 'C-615', 'else without braces')
        match = re.match(r'^\s*(?:\} else )?(if|for|while) \(', line)
        if match is None or re.match(r'^\s*\} while \(', line):
            continue
        text, index, depth, last_number = line[match.end():], 0, 1, number
        while True:
            for index, character in enumerate(text):
                depth += {'(': 1, ')': -1}.get(character, 0)
                if depth == 0:
                    break
            if depth == 0 or last_number >= item.last_line:
                break
            last_number += 1
            text = source.get_code_line(last_number)
        rest = text[index + 1:].strip()
        if match.group(1) != 'if' and (rest in (';', '{}') or rest == '' and source.get_code_line(
                last_number + 1).strip() == ';'):
            add(number, 'C-702', 'loop without a body')
        elif not rest.startswith('{'):
            add(number, 'C-615', '%s without braces' % match.group(1))
        elif match.group(1) != 'if' and rest == '{' and source.get_code_line(last_number + 1).strip() == '}':
            add(number, 'C-702', 'loop without a body')
    if item.get_function().group('name') == 'main':
        for number, line in lines:
            if re.search(r'^\s*return (?![01];)-?[0-9]|\bEXIT_(SUCCESS|FAILURE)\b', line):
                add(number, 'C-904', 'main does not end with 0 or 1')


def check_line_comments(source, add):
    """Check the // comments."""
    alone_lines = set()
    for comment in source.comments:
        if comment.kind != 'line' or DIRECTIVE_COMMENT.match(comment.text):
            continue
        text = comment.text.strip()
        if comment.alone:
            alone_lines.add(comment.first_line)
        if re.search(r'[.;:]$', text) and 'http' not in text:
            add(comment.first_line, 'C-502', 'comment ends with punctuation')
        if CAPITALIZED_WORD.match(text) or CAPITALIZED_WORD.match(re.sub(r'^NOTE: ', '', text)):
            add(comment.first_line, 'C-502', 'comment starts with a capital letter')

    # one line, after a blank line or an opening line, directly above its code
    for number in sorted(alone_lines):
        if number - 1 in alone_lines:
            add(number, 'C-502', 'comment has more than one line')
            continue
        previous_line = source.get_code_line(number - 1).rstrip()
        if number > 1 and previous_line.strip() != '' and not OPENING_LINE.search(previous_line):
            add(number, 'C-503', 'comment follows code without a blank line')
        if source.get_line(number + 1).strip() == '':
            add(number, 'C-503', 'comment is followed by a blank line')


def check_block_comments(source, add):
    """Check the block comments."""
    for comment in source.comments:
        if comment.kind != 'block':
            continue
        if comment.first_line == comment.last_line:
            add(comment.first_line, 'C-501', 'block comment on one line')
            continue
        if not comment.alone or source.get_line(comment.first_line).strip() != '/*':
            add(comment.first_line, 'C-501', '/* is not alone on its line')
        if source.get_line(comment.last_line).strip() != '*/':
            add(comment.last_line, 'C-501', '*/ is not alone on its line')
        for number in range(comment.first_line + 1, comment.last_line):
            match = re.match(r'^\s*\* ([^\s@\\|#=*-].*)$', source.get_line(number))
            if match is None:
                add(number, 'C-501', 'line is not " * " and a sentence')
            elif not re.search(r'[.!?:]$', match.group(1).rstrip()):
                add(number, 'C-501', 'sentence without a full stop')
            elif TWO_SENTENCES.search(match.group(1)):
                add(number, 'C-501', 'two sentences on one line')


def check_idioms(source, add):
    """Check the idioms of the table."""
    for rule, message, pattern, scope, view, allowed_lines, allowed_paths in IDIOMS:
        if not is_in_scope(source.relative_path, scope):
            continue
        if allowed_paths is not None and re.search(allowed_paths, source.relative_path):
            continue
        for number, line in enumerate(source.code_lines if view == 'code' else source.lines, 1):
            if re.search(pattern, line) and not (allowed_lines is not None and re.search(allowed_lines, line)):
                add(number, rule, message)


def read_public_names(root, source):
    """Return the names of the functions and variables that the own header of a source declares."""
    header = None if source.relative_path.endswith('.h') else get_own_header(source)
    path = os.path.join(root, os.path.dirname(source.relative_path), header) if header else ''
    if not os.path.isfile(path):
        return set()
    items = read_items(Source(path, header))
    functions = [item.get_function() for item in items if item.get_function() is not None]
    variables = [get_variable_name(item) for item in items if item.head.startswith('extern ')]
    return set([function.group('name') for function in functions] + variables)


def check(root, path, formatter, fix):
    """Check one C file, return the findings as (path, line, rule, message)."""
    findings = []

    def add(number, rule, message):
        findings.append((path, number, rule, message))

    check_layout(root, path, formatter, fix, add)
    source = Source(os.path.join(root, path), path)
    items = read_items(source)
    check_file(source, add)
    check_includes(root, source, add)
    check_undefined_names(source, add)
    check_include_order(source, add)
    public_names = read_public_names(root, source)
    check_functions(source, items, public_names, add)
    check_variables(source, items, public_names, add)
    check_types(source, items, add)
    check_constants(source, items, add)
    for item in items:
        if item.body_line and item.get_function() is not None:
            check_allocations(source, item, add)
            check_body(source, item, add)
            check_conditions(source, item, add)
    check_line_comments(source, add)
    check_block_comments(source, add)
    check_idioms(source, add)
    for comment in source.comments:
        if re.search(r'\b(TODO|FIXME)\b', comment.text):
            add(comment.first_line, 'C-504', 'TODO or FIXME')
    return findings


def check_headers(root, path, add):
    """Check that every header of a folder that declares a function has its source, and where the files stand."""
    files = sorted(os.path.relpath(os.path.join(parent, name), os.path.join(root, path)).replace(os.sep, '/')
                   for parent, _, names in os.walk(os.path.join(root, path)) for name in names)
    sources = [os.path.basename(file) for file in files if file.endswith('.c')]
    has_folders = any(file.startswith(('include/', 'src/', 'tests/')) for file in files)
    for file in files:
        inner = '%s/%s' % (path, file)

        # a file with another ending is not checked, so it is not allowed
        if file.endswith(FOREIGN_ENDINGS):
            add(inner, 1, 'C-203', 'a C file ends in .h or .c')
        if has_folders and re.match(r'^([A-Z]\w*\.c|test_\w+\.c|\w+\.h)$', file):
            add(inner, 1, 'C-201', 'the project has folders, but this file lies beside them')
        if is_declaring_header(file) and os.path.basename(file)[:-2] + '.c' not in sources:
            if any(item.get_function() is not None for item in read_items(Source(os.path.join(root, inner), inner))):
                add(inner, 1, 'C-202', 'header without its source file')


def check_projects(root, folders):
    """Check the folders of the projects, return the findings as (path, line, rule, message)."""
    findings = []

    def add(path, number, rule, message):
        findings.append((path, number, rule, message))

    for folder in folders:
        pattern = r'^[0-9]{2,3}_[a-z][a-z0-9_]*$' if folder == 'examples' else r'^[a-z][a-z0-9_]*$'
        base = os.path.join(root, folder)
        for name in sorted(os.listdir(base)) if os.path.isdir(base) else ():
            path = '%s/%s' % (folder, name)
            if name == 'README.md':
                continue
            if not os.path.isdir(os.path.join(base, name)):
                add(path, 0, 'C-201', 'file outside the folder of a project')
                continue
            if path != SHARED_FOLDER and not re.match(pattern, name):
                add(path, 0, 'C-201', 'folder name is not %s' % (
                    'NN_name in lower case' if folder == 'examples' else 'in lower case'))
            if path != SHARED_FOLDER and not os.path.isfile(os.path.join(base, name, 'CMakeLists.txt')):
                add(path, 0, 'C-201', 'project without CMakeLists.txt')
            check_headers(root, path, add)
    return findings
