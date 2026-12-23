"""Check the C files against the rules of docs/STYLE-C.md, used by check_style.py."""

import bisect
import difflib
import functools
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
SHARED_FOLDER = re.compile(r'^lectures/[0-9]{3}_common$')

# folder of the lectures, the name of a project in it starts with the number of the lecture: three digits, a word or a few
LECTURE_FOLDER = 'lectures'
LECTURE_NAME = re.compile(r'^[0-9]{3}_[a-z][a-z0-9_]{0,20}$')

# converter of an enum, its switch or its chain of if needs no comments
CONVERTER = re.compile(r'^(from|to)[A-Z]\w*Type$')

# value of a flag: one bit, as a shift or as a number
SHIFTED_BIT = re.compile(r'^1U? << [0-9]+$')

# most characters of a line, the formatter leaves a long comment as it is
LINE_LENGTH = 100

# most lines between the braces of a function
FUNCTION_LINES = 40

# header and source with what two test files need, the source is no test program
TEST_HELPERS = 'test_Helpers'

# parts of the README.md of a program, and the most characters of a line of its text
README_PARTS = ('## Build', '## Run', '## Output')
README_LINE = 90

# names of the headers whose use can be seen in the code, a header without one of them is not needed
HEADER_NAMES = {
    'limits': r'\b(CHAR_BIT|[A-Z]+_(MIN|MAX))\b',
    'stdbool': r'\b(bool|true|false)\b',
    'stddef': r'\b(NULL|size_t|ptrdiff_t|offsetof)\b',
    'stdint': r'\b(u?int(ptr|max|_least[0-9]+|_fast[0-9]+|[0-9]+)_t|U?INT[0-9A-Z_]*_(MIN|MAX))\b',
    'stdlib': r'\b(malloc|calloc|realloc|free|strto\w+|rand|srand|qsort|bsearch|abs|getenv|system|size_t|NULL|EXIT_\w+)\b',
    'string': r'\b(str|mem)[a-z]+\(|\b(size_t|NULL)\b',
    'time': r'\b(time|clock|difftime|mktime|strftime|localtime|gmtime|time_t|clock_t|CLOCKS_PER_SEC|tm)\b',
}

# line of a text that begins a list in Markdown, and one that goes on in it
LIST_MARK = re.compile(r'^ {0,3}[-+*] ')

# functions of the library whose int says that something went wrong or is different, it is compared with a number
NUMBER_FUNCTIONS = ('ferror', 'feof', 'fclose', 'fflush', 'fseek', 'remove', 'rename', 'strcmp', 'strncmp', 'memcmp', 'scanf', 'fscanf', 'sscanf',
                    'printf', 'fprintf', 'snprintf', 'fputs', 'system')

# type of a member or a result that is a number
NUMBER_TYPE = re.compile(r'^(?:(?:const|static|unsigned|signed|long|short) )*(?:char|int|long|float|double|size_t|ptrdiff_t|u?int[0-9]+_t|clock_t|time_t)$')

# texts that say how many characters have room, with one place less when Enter comes into the array too
ROOMS = ((1, "room for %d characters and '\\0'"), (2, "room for %d characters, Enter and '\\0'"))

# program that has a header with its settings
SETTINGS_HEADER = 'Settings.h'

# numbers that a calculation may hold: nothing, one, a half or a pair, the bits of a byte
KNOWN_NUMBERS = (0, 1, 2, 8)
NUMBER = r'(?<![\w.])(0x[0-9A-Fa-f]+|[0-9]+(?:\.[0-9]*)?(?:[eE][-+]?[0-9]+)?)[uUlLfF]*(?![\w.])'
CALCULATION = re.compile(r'(?: |\()(?:[-+*/%&|^]|<<|>>)=? -?' + NUMBER)
CALCULATED = re.compile(NUMBER + r' (?:[-+*/%&|^]|<<|>>) ')
RETURNED = re.compile(r'\breturn -?' + NUMBER + ';')

# type of a member or a result that is an enum, and an int that gets its first value from a name or a call
ENUM_TYPE = re.compile(r'^(?:const )?enum \w+$')
KEPT_INT = re.compile(r'^\s+(?:static )?(?:const )?int (?P<name>\w+) = (?P<value>\w+)(?P<call>\(.*\))?;$')

# comment above a check of a test: it says what is done or what must be true, so it has a verb
LABEL_START = re.compile(r'^(?:an?|the|some|one|two|three|four|five|six|also|from|with|without|in|on|at|before|after|behind) ')
VERB = re.compile(r'\b(?:must|is|are|was|were|has|have|had|does|do|can|gives?|gets?|needs?|ends?|works?|wrote|stays?|changes?|comes?|goes|stands?|'
                  r'holds?|keeps?|takes?|reach(?:es|ed)?|starts?|makes?|counts?|says?|fits?|fails?|decides?|belongs?|fills?|grows?|leaves?|adds?|cannot)\b')

# first word of a comment that is an order
ORDER = re.compile(r'^(?:add|ask|change|check|clear|close|compare|connect|count|create|export|fill|free|get|give|hand|import|iterate|load|make|print|'
                   r'read|remove|reverse|round|run|save|set|show|sort|start|swap|take|tell|toggle|write) ')

# sentence for a failure, it is always: The result is false when ...
FAILURE = re.compile(r'\b(?:[Rr]eturns?|gives?) (?:false|NULL|-1)\b|, (?:false|NULL|-1) when\b')

# plural names of an int that are no number of things: measures, a set of bits, a value that comes from somewhere,
# and a name such as totalWithChecks, whose first word says what it is
PLURAL = re.compile(r'^(?!from[A-Z]|\w+With[A-Z])(?:\w*[a-z])??(?P<word>[A-Z]?[a-z]*(?:[a-rt-z](?<![iu])s|eople|hildren))$')
MEASURES = ('minutes', 'hours', 'seconds', 'cents', 'euros', 'grams', 'kilograms', 'litres', 'metres', 'kilometres', 'degrees', 'points')

# line that leaves a function or a loop
LEAVING = re.compile(r'^\s*(?:return\b.*|break|continue);\s*$')

# checks of a test
TEST_CHECK = re.compile(r'^\s*(?:CHECK_|check)[A-Z]\w*\(')

# words that make two sentences of one thing
ARTICLE = re.compile(r'\b(?:the|this|that|an?) ')

# checks of the test header: their first argument is the tested value
CHECK_CALL = re.compile(r'\b(?:CHECK_INT|CHECK_TEXT|checkInt|checkText)\(')

# limits of the standard library, their names are given
LIBRARY_LIMITS = (r'(?:S?CHAR|UCHAR|U?SHRT|U?INT|U?L?LONG|SIZE|U?INT[0-9]+|U?INT_(?:LEAST|FAST)[0-9]+|U?INTPTR|U?INTMAX|PTRDIFF|'
                  r'WCHAR|WINT|SIG_ATOMIC|FLT|L?DBL|(?:FLT|L?DBL)(?:_10)?_(?:EXP|10_EXP)|RAND|FOPEN|FILENAME|TMP|MB_LEN|MB_CUR|EXP)')

# type of a parameter that has no name
NAMELESS = re.compile(r'^(?:const )*(?:(?:struct|union|enum) \w+|(?:(?:unsigned|signed|long|short) )*'
                      r'(?:void|bool|char|short|int|long|float|double|unsigned|signed|FILE|size_t|time_t|clock_t|u?int[0-9]+_t))$')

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
    ('C-208', '#ifdef', r'^\s*#\s*ifdef\b', 'all', 'line', None, None),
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
    ('C-311', 'header that changes with a build option', r'^\s*#\s*(if|ifdef|elif)\b', 'headers', 'code', None, None),
    ('C-401', 'typedef of our own', r'\btypedef\b', 'all', 'code', None, None),
    ('C-405', 'cast of new memory', r'\([\w ]+\*+\) ?(malloc|calloc|realloc)\(', 'all', 'code', None, None),
    ('C-405', 'size from a type', r'\b(malloc|calloc|realloc)\(.*\bsizeof\((struct|union|enum|char|int|double|float|'
     r'bool|size_t|u?int[0-9]+_t|unsigned|long|short)\b', 'all', 'code', None, None),
    ('C-406', 'the old pointer takes the result of realloc', r'(?<![\w.>])([\w.>\[\]-]+) = .*\brealloc\(\1,', 'all', 'code',
     None, None),
    ('C-505', 'warning switched off', r'NOLINTNEXTLINE|NOLINTBEGIN|NOLINT\(|cppcheck-suppress|#\s*pragma \w+ diagnostic',
     'all', 'line', None, None),
    ('C-601', 'U after a decimal number that is not shifted, or a small u',
     r'(?<![\w.])([0-9]+([uU](?! <<)|u)|0x[0-9A-Fa-f]+u)', 'all', 'code', None, None),
    ('C-601', 'lower-case hex digit', r'\b0x[0-9A-Fa-f]*[a-f]', 'all', 'code', None, None),
    ('C-602', 'result of a function cast to void', r'\(void\)\s*[\w.>-]+\(', 'all', 'code', None, None),
    ('C-603', 'index++ or index += 1', r'[\w\])](\+\+|--)(?!\w)|[+-]= 1;', 'all', 'code', None, None),
    ('C-603', 'name = name + 1', r'(?<![\w.>*\]-])([\w.>\[\]-]+) = \1 [+-] 1;', 'all', 'code', None, None),
    ('C-618', 'name = name + value', r'(?<![\w.>*\]-])([\w.>\[\]-]+) = \1 [-+|&] (?!1;)', 'all', 'code', None, None),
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
    ('C-611', 'number without a name behind case', r'^\s*case -?[0-9]', 'all', 'code', None, TEST_FILES),
    ('C-612', 'goto', r'\bgoto\b', 'all', 'code', None, None),
    ('C-612', 'do', r'^\s*do\b', 'all', 'code', None, None),
    ('C-613', 'comparison with true or false', r'[=!]= (true|false)\b|\b(true|false) [=!]=', 'all', 'code', None, None),
    ('C-613', 'result of a comparison that is not compared with 0',
     r'!(strcmp|strncmp|memcmp)\(|\b(if|while) \((strcmp|strncmp|memcmp)\((?:[^()]|\([^()]*\))*\)\) \{', 'all', 'code',
     None, None),
    ('C-701', 'index that is not declared in the for', r'\bfor \((;|\**\w+ = )', 'all', 'code', None, None),
    ('C-703', 'loop that ends with feof', r'\bwhile \(.*\bfeof\(', 'all', 'code', None, None),
    ('C-801', 'abbreviated name', r'(?<![.>])\b(msg|buf|len|idx|cnt|ptr|tmp|str|num|arr|ret|res)([A-Z]\w*)?\b|(?<![.>])\bit\b|'
     r'[a-z](Msg|Buf|Len|Idx|Cnt|Ptr|Tmp|Str|Num|Arr)\b', 'all', 'code', None, None),
    ('C-801', 'name of one letter', r'\b(?!(?:return|else|case|goto)\b)[a-z]\w* \**[a-z]( = |[\[;,)])', 'all', 'code', None,
     None),
    ('C-801', 'helper for a width that does not name the type, such as readUint16',
     r'\b(?i:(?:get|set|put|read|write|store|load|rd|wr|ld|st)_?(?:[usi]|be|le)?_?(?:8|16|24|32|64)(?:be|le)?)\b', 'all', 'code', None, None),
    ('C-802', 'MAX or MIN in a name',
     r'\b(MAX|MIN)_|\b(max|min)[A-Z]|\b(?!%s_(?:MAX|MIN)\b)[A-Z]\w*_(MAX|MIN)\b|\b[a-z]\w*(Max|Min)\b' % LIBRARY_LIMITS, 'all', 'code',
     None, None),
    ('C-809', 'number of things that does not end in Count', r'\b(numberOf|numOf|amountOf|countOf)[A-Z]', 'all', 'code', None, None),
    ('C-803', 'unit in a name', r'\b[a-z]\w*(Ms|Msec|Millis)\b(?!\()', 'all', 'code', None, None),
    ('C-803', 'time constant that does not end in _PERIOD_MSEC, _TIMEOUT_MSEC or _DELAY_MSEC',
     r'\b[A-Z][A-Z0-9_]*(?<!_PERIOD)(?<!_TIMEOUT)(?<!_DELAY)_MSEC\b|\b(?!CLOCKS_)[A-Z][A-Z0-9_]*_(MS|SEC|TIME)\b', 'all', 'code', None, None),
    ('C-804', 'question that starts with has or can', r'\bbool (has|can)[A-Z]\w*\(', 'all', 'code', None, None),
    ('C-804', 'bool whose name is no adjective or participle', r'\bbool \**(is|has|can|may)[A-Z]\w*( =|;|,|\)|\[)', 'all', 'code', None,
     None),
    ('C-805', 'lookup with find or By', r'\bfind[A-Z]\w*\(|\bget\w*By[A-Z]\w*\(', 'all', 'code', None, None),
    ('C-806', 'unsigned, long or short', r'\b(unsigned(?! (?:char|int)\b)|(?<!long )long(?! long\b)|short)\b', 'all', 'code',
     r'\blong \w+ = (strtol|ftell)\(', None),
    ('C-806', 'yes or no that is not bool, true or false', r'\b(_Bool|BOOL|TRUE|FALSE)\b|'
     r'\b(int|char) \w+ = (true|false);', 'all', 'code', None, None),
    ('C-807', 'name with the letter A or B', r'\b[a-z][a-zA-Z]*[a-z][AB]\b', 'all', 'code', None, None),
    ('C-807', 'name with the number 1 or 2', r'\b[a-z][a-zA-Z]*[12]\b(?!\()', 'all', 'code', None, None),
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
    ('T-105', 'test that waits', r'\b(?:sleep|usleep|nanosleep|Sleep)\(', 'tests', 'code', None, None),
    ('T-106', 'check that can never fail', r'\bCHECK_TRUE\((true|1)\)', 'tests', 'code', None, None),
    ('T-101', 'assert in a test', r'\bassert\(', 'tests', 'code', None, None),
    ('T-101', 'the tested value is not the first argument',
     r'\b(CHECK_INT|CHECK_TEXT|checkInt|checkText)\((const )?(int |char )?expected\b', 'all', 'code', None, None),
)

# rules that the functions below check
FUNCTION_RULES = ('C-101', 'C-102', 'C-201', 'C-202', 'C-203', 'C-204', 'C-205', 'C-206', 'C-207', 'C-208', 'C-209', 'C-212', 'C-213',
                  'C-216', 'C-301', 'C-302', 'C-303', 'C-304', 'C-309', 'C-310', 'C-312', 'C-402', 'C-403', 'C-404', 'C-407', 'C-408',
                  'C-410', 'C-411', 'C-412', 'C-413', 'C-414', 'C-501', 'C-502', 'C-503', 'C-504', 'C-506', 'C-507', 'C-510', 'C-511', 'C-512', 'C-513',
                  'C-514', 'C-604', 'C-606', 'C-609', 'C-610', 'C-611', 'C-613', 'C-615', 'C-616', 'C-617', 'C-702', 'C-804', 'C-806',
                  'C-808', 'C-809', 'C-901', 'C-903', 'C-904', 'C-905', 'C-909', 'C-910', 'C-911', 'C-912', 'T-101', 'T-102', 'T-103', 'T-104', 'T-109', 'T-110',
                  'T-111')

# rules that the compiler checks in style_const.py
CONST_RULES = ('C-306', 'C-307', 'C-607')

RULES = FUNCTION_RULES + CONST_RULES + tuple(sorted(set(idiom[0] for idiom in IDIOMS) - set(FUNCTION_RULES)))

# line with one value of an enum
ENUM_VALUE = r'^\s+[A-Z]\w*( = [^,]+)?,?\s*$'

# head of a function: type, name and parameters
FUNCTION = re.compile(r'^(?!typedef\b)(?P<type>[\w\s*]*[\s*])(?P<name>\w+)\((?P<parameters>.*)\)$')

# statement that gets memory or a file, or nothing when there is none
ALLOCATION = re.compile(r'\b(malloc|calloc|realloc|fopen|tmpfile)\(')
KEPT_ALLOCATION = re.compile(r'(?<![\w.>])(?P<name>[\w.>\[\]-]+) = (\([\w *]+\) ?)?(malloc|calloc|realloc|fopen|tmpfile)\(')

# words that say who has to free something
OWNERSHIP = re.compile(r'\b(frees?|freed|closes?|belongs?|owns?)\b', re.IGNORECASE)


# parameter or variable: the words of its type, its stars, its name and the brackets of an array
VARIABLE = re.compile(r'^(?P<type>(?:\w+ )+)(?P<stars>\**)(?P<name>\w+)(?P<brackets>\[.*)?$')

# value that stands alone where a condition is asked for, after ! also before the end of a statement; the last part of a comparison
# before ? is no such value
CONDITION = re.compile(r'(?:(?:\b(?:if|while) \(|&& |\|\| |^\s*for \([^;]*; )\(*(?P<star>\*?)(?P<name>\w+)(?=\)| &&| \|\||;)|'
                       r'(?<![=<>!]= )(?<![=<>!])(?:= |\breturn )(?P<choice_star>\*?)(?P<choice>\w+)(?= \? )|'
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


def split_project(root, path):
    """Return the name of the project, as its CMakeLists.txt gives it, and the path inside the project.

    The folder has the number and the subject of the lecture, the project the name of the program."""
    parts = path.split('/')
    if len(parts) < 3:
        return '', ''
    cmake = os.path.join(root, *parts[:2], 'CMakeLists.txt')
    if os.path.isfile(cmake):
        with open(cmake, encoding='utf-8', errors='replace') as file:
            match = re.search(r'(?m)^project\((\w+)', file.read())
        if match:
            return match.group(1), '/'.join(parts[2:])
    return re.sub(r'^[0-9]+_', '', parts[1]), '/'.join(parts[2:])


def get_upper_snake(name):
    """Return a PascalCase name in UPPER_SNAKE."""
    return re.sub(r'(?<=[a-z0-9])(?=[A-Z])|(?<=[A-Z])(?=[A-Z][a-z])', '_', name).upper()


def find_shared_folder(root):
    """Return the full path of the folder with the tools of the learners, the root of the repository without one."""
    base = os.path.join(root, LECTURE_FOLDER)
    names = sorted(os.listdir(base)) if os.path.isdir(base) else []
    return next((os.path.join(base, name) for name in names if SHARED_FOLDER.match('%s/%s' % (LECTURE_FOLDER, name))), root)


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


def check_file(root, source, add):
    """Check the rules about names, guard and the first lines of a file."""
    project, inner = split_project(root, source.relative_path)
    folder, name = os.path.split(inner)
    stem = os.path.splitext(name)[0]
    is_header = name.endswith('.h')
    is_flat = folder == '' and not name.startswith('test_') and re.search(
        r'(?m)^\w+ main\(', '\n'.join(source.code_lines)) is None
    is_library = (folder.split('/')[0] in ('include', 'src') or is_flat) and stem != 'main'
    if source.carriage_return_lines:
        add(source.carriage_return_lines[0], 'C-102', 'line ends with CR LF')
    for number, line in enumerate(source.lines, 1):
        if len(line) > LINE_LENGTH:
            add(number, 'C-101', 'line of %d characters, at most %d' % (len(line), LINE_LENGTH))
    if not source.text.endswith('\n'):
        add(len(source.lines), 'C-102', 'the last line has no end')
    has_start = re.search(r'(?m)^\s*#\s*(ifndef|include)\b', source.text) is not None
    if has_start and source.get_line(1).lstrip().startswith(('//', '/*')):
        add(1, 'C-209', 'file starts with a comment')

    # names of files
    if name == TEST_HEADER:
        if not SHARED_FOLDER.match(os.path.dirname(source.relative_path)):
            add(1, 'T-101', 'the test header is not in the shared folder lectures/NNN_common')
    elif stem == TEST_HELPERS and folder in ('', 'tests'):
        pass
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
        if match and '/' not in match.group(1) and os.path.isfile(os.path.join(find_shared_folder(root), match.group(1))):
            continue
        if match and not os.path.isfile(os.path.join(folder, match.group(1))):
            add(number, 'C-207', 'own header without its relative path')
        elif match and not os.path.normpath(os.path.join(folder, match.group(1))).startswith(project):
            add(number, 'C-201', 'header of another project')


def check_undefined_names(source, add):
    """Check that #ifndef is only the guard, which stands on the first line of a header."""
    for number, line in enumerate(source.code_lines, 1):
        is_guard = source.relative_path.endswith('.h') and number == 1
        if re.match(r'^\s*#\s*ifndef\b', line) and not is_guard:
            add(number, 'C-208', '#ifndef that is no guard, write #if !defined(NAME)')


def check_include_order(source, add):
    """Check that the standard library comes first, then the own headers, each as one sorted group.

    In a test the test header is a group of its own between the two."""
    is_own_first = not source.relative_path.endswith('.h') and get_own_header(source) is not None
    is_test = is_test_file(source.relative_path)
    groups, previous_line = [], ''
    for number, line in enumerate(source.lines, 1):
        match = re.match(r'^#include ([<"][^>"]+)[>"]', line)
        if match and not (is_own_first and not groups and number == 1):
            if not re.match(r'^#include ', previous_line) or not groups:
                groups.append([])
            groups[-1].append((number, match.group(1)))
        previous_line = line

    # the groups in their order: standard library, test header of a test, own headers
    names_of_kinds = ('the standard library', 'the test header', 'the own headers')
    kinds = []
    for group in groups:
        names = [name for _, name in group]
        found = [0 if name[0] == '<' else 1 if is_test and name == '"' + TEST_HEADER else 2 for name in names]
        if len(set(found)) > 1:
            add(group[0][0], 'C-206', 'no blank line between %s' % ' and '.join(names_of_kinds[kind] for kind in sorted(set(found))))
        elif found[0] in kinds:
            add(group[0][0], 'C-206', 'more than one group of the same kind')
        elif kinds and found[0] < max(kinds):
            add(group[0][0], 'C-206', '%s come after %s' % (names_of_kinds[found[0]], names_of_kinds[max(kinds)]))
        elif names != sorted(names):
            add(group[0][0], 'C-206', 'the group is not sorted')
        kinds += found


def check_needed_headers(source, add):
    """Check that a file uses a name of each header of the standard library that it includes."""
    code = '\n'.join('' if re.match(r'^\s*#\s*include\b', line) else line for line in source.code_lines)
    for number, line in enumerate(source.lines, 1):
        match = re.match(r'^\s*#\s*include <(\w+)\.h>', line)
        if match and match.group(1) in HEADER_NAMES and not re.search(HEADER_NAMES[match.group(1)], code):
            add(number, 'C-206', 'the file uses nothing of this header')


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


def split_arguments(text):
    """Return the parts between the commas of a list that stand outside of its brackets."""
    parts, depth = [''], 0
    for character in text:
        depth += {'(': 1, '[': 1, '{': 1, ')': -1, ']': -1, '}': -1}.get(character, 0)
        if character == ',' and depth == 0:
            parts.append('')
        else:
            parts[-1] += character
    return [part.strip() for part in parts]


def is_nameless(parameter):
    """Tell whether a parameter, or one of a function to which it points, has no name."""
    pointer = re.match(r'^.*?\(\*\w*(?:\[[^\]]*\])*\)\((?P<parameters>.*)\)$', parameter)
    if pointer:
        return pointer.group('parameters') != 'void' and any(map(is_nameless, split_arguments(pointer.group('parameters'))))
    words = re.sub(r'\[[^\]]*\]', '', parameter).strip()
    return words.endswith('*') or NAMELESS.match(words) is not None


def list_const_values(parameter):
    """Return the value parameters with const in a parameter: itself, or those of the function to which it points."""
    pointer = re.match(r'^.*?\(\*\w*(?:\[[^\]]*\])*\)\((?P<parameters>.*)\)$', parameter)
    if pointer:
        return [value for one in split_arguments(pointer.group('parameters')) for value in list_const_values(one)]
    return [parameter] if re.search(r'\bconst\b', parameter) and not re.search(r'[*\[]', parameter) else []


def check_parameters(item, function, add):
    """Check that every parameter has a name, the one of a converter the name of its type, and a value no const in a declaration."""
    name, text = function.group('name'), function.group('parameters').strip()
    parameters = [] if text in ('', 'void') else [parameter for parameter in split_arguments(text) if parameter != '...']
    for parameter in parameters:
        if is_nameless(parameter):
            add(item.first_line, 'C-310', 'parameter without a name: %s' % parameter)
        for value in list_const_values(parameter) if not item.body_line or '(*' in parameter else ():
            add(item.first_line, 'C-307', 'const in a declaration, it belongs only into the definition: %s' % value)
    if CONVERTER.match(name) and len(parameters) == 1:
        wanted = re.sub(r'^(from|to)', '', name)
        wanted = wanted[0].lower() + wanted[1:]
        if re.sub(r'\[[^\]]*\]$', '', parameters[0]).split()[-1].lstrip('*') != wanted:
            add(item.first_line, 'C-413', 'the parameter of the converter is not called %s' % wanted)


def check_converters(items, add):
    """Check that the converters of an enum stand directly below it, and that from is a switch and to a chain of if."""
    for index, item in enumerate(items):
        function = item.get_function()
        match = CONVERTER.match(function.group('name')) if function else None
        if match is None:
            continue
        has_switch = re.search(r'\bswitch \(', item.body) is not None
        if item.body_line and has_switch != (match.group(1) == 'from'):
            add(item.first_line, 'C-413', 'from is a switch, to is a chain of if')
        head = 'enum ' + function.group('name')[len(match.group(1)):]
        place = next((number for number, other in enumerate(items) if other.get_head() == head and other.body_line), None)
        between = items[place + 1:index] if place is not None and place < index else ()
        if not all(other.get_function() and CONVERTER.match(other.get_function().group('name')) for other in between):
            if not item.body_line or not any(is_declaration_of(other, function) for other in items[:index]):
                add(item.first_line, 'C-413', 'the converter does not stand directly below %s' % head)


def is_declaration_of(item, function):
    """Tell whether an item declares a function without defining it."""
    return not item.body_line and item.get_function() is not None and item.get_function().group('name') == function.group('name')


def check_order(root, source, items, add):
    """Check a source with a header: static helpers at the top without a prototype, then the functions as the header has them."""
    header = None if source.relative_path.endswith('.h') else get_own_header(source)
    path = os.path.join(root, os.path.dirname(source.relative_path), header) if header else ''
    if not os.path.isfile(path):
        return
    declared = [item.get_function().group('name') for item in read_items(Source(path, header)) if item.get_function() is not None]
    functions = [(index, item, item.get_function()) for index, item in enumerate(items) if item.get_function() is not None]
    is_public_seen, defined = False, []
    for index, item, function in functions:
        name = function.group('name')
        if name in declared:
            is_public_seen = is_public_seen or bool(item.body_line)
            defined += [name] * bool(item.body_line)
        elif item.body_line and is_public_seen:
            add(item.first_line, 'C-213', 'helper below a function of the header')
        elif not item.body_line:
            # only a table or a function above the definition may need the prototype
            end = next((other for other, later, _ in functions if other > index and later.body_line
                        and later.get_function().group('name') == name), len(items))
            if not any(re.search(r'\b%s\b' % name, later.head + later.body) for later in items[index + 1:end]):
                add(item.first_line, 'C-213', 'prototype of a helper that could stand here itself')
    if defined != [name for name in declared if name in defined]:
        add(1, 'C-213', 'the functions do not stand in the order of the header')


def check_test_order(source, items, add):
    """Check that nothing stands below main in a test, its helpers and its tests stand above it."""
    functions = [item for item in items if item.get_function() is not None and item.body_line]
    names = [item.get_function().group('name') for item in functions]
    for item in functions[names.index('main') + 1:] if is_test_file(source.relative_path) and 'main' in names else ():
        add(item.first_line, 'C-212', 'function below main, in a test helpers and tests stand above it')


def check_functions(source, items, public_names, add):
    """Check the functions: static, declared, commented and with their parameters."""
    is_header = is_declaring_header(source.relative_path)
    is_any_header = source.relative_path.endswith('.h')
    is_test = is_test_file(source.relative_path)
    is_test_program = re.search(r'/test_[^/]*\.c$', source.relative_path) and not source.relative_path.endswith(
        '/%s.c' % TEST_HELPERS)
    functions = [(item, item.get_function()) for item in items if item.get_function() is not None]
    is_program = any(function.group('name') == 'main' for _, function in functions)
    known = set(public_names)
    for item, function in functions:
        name, result = function.group('name'), function.group('type')
        is_first = name not in known and name != 'main'
        known.add(name)
        check_parameters(item, function, add)
        check_result_parameter(item, function, add)
        if source.get_line(item.first_line - 1).startswith('//'):
            add(item.first_line, 'C-309', '// above a function, its comment is a block comment')
        if is_any_header and item.body_line:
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
            elif re.match(r'^is[A-Z]', name) and not re.match(r'^/\*\n\s*\* Check ', comment):
                add(item.first_line, 'C-507', 'the comment of a question does not start with Check')
            elif '*' in result and 'const' not in result and not OWNERSHIP.search(comment):
                add(item.first_line, 'C-407', 'the comment does not say to whom the memory belongs')

    # what a header creates it also frees
    names = [function.group('name') for _, function in functions]
    endings = [name[len('free'):] for name in names if name.startswith('free')]
    for item, function in functions if is_header else ():
        match = re.match(r'^create([A-Z]\w*)$', function.group('name'))
        if match and '*' in function.group('type') and not any(match.group(1).startswith(ending) for ending in endings):
            add(item.first_line, 'C-408', 'create without its free')
        if re.match(r'^(destroy|delete)[A-Z]', function.group('name')):
            add(item.first_line, 'C-408', 'the other half of createName is freeName')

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
    if is_test_program and not is_program:
        add(1, 'T-102', 'test file without main')
    for item, function in functions:
        if (is_test_program and function.group('name') == 'main' and item.body_line
                and 'return testResult();' not in item.body):
            add(item.first_line, 'T-104', 'main does not end with return testResult();')
        if is_test_program and function.group('name') == 'main' and item.body_line:
            check_test_main(source, item, add)


def check_result_parameter(item, function, add):
    """Check that a function that makes or reads something gives it back through its last parameter.

    An array and its size stand together, a file is no result."""
    if not re.match(r'^(make|read|parse|get)[A-Z]', function.group('name')) or not re.search(r'\b(bool|enum)\b', function.group('type')):
        return
    parameters = split_arguments(function.group('parameters'))
    is_result = [re.match(r'^(?!const\b|FILE\b|char\b|void\b)[\w ]+ \*\w+$', parameter) is not None for parameter in parameters]
    if is_result[0] and not is_result[-1]:
        add(item.first_line, 'C-903', 'the result is not the last parameter')


def check_found_values(root, source, item, add):
    """Check that a test looks at a pointer that may be NULL before it uses it."""
    if not is_test_file(source.relative_path):
        return
    _, results = get_kinds(root, '/'.join(source.relative_path.split('/')[:2]))
    for number in range(item.body_line + 1, item.last_line):
        match = re.match(r'^\s+(?:const )?(?:(?:struct|union|unsigned) )?\w+ \*(\w+) = (\w+)\(.*\);$', source.get_code_line(number).rstrip())
        if match and results.get(match.group(2)) == 'pointer' and not re.match(r'^\s+(if \(%s == NULL\) \{|CHECK_TRUE\(%s != NULL\);)$' % (
                (match.group(1),) * 2), source.get_code_line(number + 1).rstrip()):
            add(number, 'T-110', '%s is used before the test has looked whether it is NULL' % match.group(1))


def check_test_main(source, item, add):
    """Check that main of every test says the same: run every test, tell the result."""
    for number in range(item.body_line + 1, item.last_line):
        line, above = source.get_code_line(number).strip(), source.get_line(number - 1).strip()
        if line == 'return testResult();' and above != '// tell the result':
            add(number, 'T-104', 'the comment above the result is not // tell the result')
        elif re.match(r'^test[A-Z]\w*\(\);$', line) and above != '// run every test' and not re.match(r'^test[A-Z]\w*\(\);$', above):
            add(number, 'T-104', 'the comment above the tests is not // run every test')


def check_variables(source, items, public_names, add):
    """Check the variables outside the functions, the own header of a source may declare one for the whole program."""
    is_header = source.relative_path.endswith('.h')
    for item in items:
        if item.is_type() or item.get_function() is not None or re.match(r'^typedef\b', item.head):
            continue
        check_variable_name(item, is_header, add)
        if re.match(r'^extern\b', item.head):
            if get_comment(source, item) is None:
                add(item.first_line, 'C-303', 'extern without a block comment above it')
            continue
        if is_header:
            add(item.first_line, 'C-301', 'the header defines a variable')
        if not is_declaring_header(source.relative_path) and not re.match(r'^static\b', item.head) and get_variable_name(
                item) not in public_names:
            add(item.first_line, 'C-303', 'variable outside a function without static')


def check_variable_name(item, is_header, add):
    """Check the name of a variable outside the functions: a const table or text is PascalCase, a single number a #define."""
    head, name = item.get_head().split(' =')[0], get_variable_name(item)
    if '(' in head or not name:
        return
    if not re.match(r'^((static|extern) )?const\b', head):
        if not re.match(r'^[a-z][A-Za-z0-9]*$', name):
            add(item.first_line, 'C-808', 'variable not in camelCase')
    elif re.search(r'[\[*]|\b(struct|union) ', head):
        if not re.match(r'^[A-Z][A-Za-z0-9]*[a-z][A-Za-z0-9]*$', name):
            add(item.first_line, 'C-808', 'const table or text outside the functions that is not in PascalCase')
    elif not is_header:
        add(item.first_line, 'C-901', 'number outside the functions that is no #define')
    elif not re.match(r'^[A-Z][A-Z0-9_]*$', name):
        add(item.first_line, 'C-808', 'constant of a header not in UPPER_SNAKE')


def get_variable_name(item):
    """Return the name of the variable that an item declares or defines, an empty text without one."""
    match = re.search(r'(\w+)(\[[^=]*\])?$', item.get_head().split(' =')[0])
    return match.group(1) if match else ''


def check_type_comments(source, items, add):
    """Check that a type has a block comment above it, and every value of an enum a comment behind it."""
    last_lines = set(comment.last_line for comment in source.comments if comment.alone and comment.kind == 'block')
    for item in items:
        match = re.match(r'^(struct|union|enum) \w+$', item.get_head())
        if match is None or not item.body_line:
            continue
        if item.first_line - 1 not in last_lines:
            add(item.first_line, 'C-410', '%s without a block comment above it' % match.group(1))
        for number in range(item.body_line, item.last_line) if match.group(1) == 'enum' else ():
            if re.match(ENUM_VALUE, source.get_code_line(number)) and '//' not in source.get_line(number):
                add(number, 'C-411', 'value of an enum without a comment')

        # an enum of lines counts them with its last value, and one without any number is only used inside of the program
        values = [(number, source.get_code_line(number).strip()) for number in range(item.body_line, item.last_line)
                  if match.group(1) == 'enum' and re.match(ENUM_VALUE, source.get_code_line(number))]
        is_counting = values and re.match(r'^\w+_COUNT\b', values[-1][1])
        is_plain = all('=' not in value for _, value in values) and not item.get_head().endswith('Type')
        for number, value in values:
            if not value.endswith(',') or not is_counting and not is_plain and '=' not in value:
                add(number, 'C-411', 'value of an enum without its number or without the comma at the end')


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
        values = [value.strip() for value in item.body.strip('{} \n').split(',') if value.strip()]
        is_plain = name != '' and all('=' not in value for value in values)
        if not re.match(r'^[A-Z]\w*Type$', name) and not is_plain:
            add(item.first_line, 'C-403', 'the name of the enum does not end in Type')
            continue
        prefix = get_upper_snake(re.sub(r'Type$', '', name)) + '_'
        if any(not value.startswith(prefix) for value in values):
            add(item.first_line, 'C-403', 'a value does not start with %s' % prefix)
        if name.endswith('FlagType'):
            if not all(is_flag(value) for value in values):
                add(item.first_line, 'C-412', 'a flag is not one bit, or it says NONE or UNKNOWN')
        elif name.endswith('Type') and (not values or not re.match(r'^\w+ = 0$', values[0])):
            add(item.first_line, 'C-403', 'the first value is not = 0')


def is_flag(value):
    """Tell whether a value of an enum is one bit with a name."""
    name, _, number = value.partition(' = ')
    if re.search(r'_(NONE|UNKNOWN)$', name):
        return False
    if SHIFTED_BIT.match(number):
        return True
    return bool(re.match(r'^(0x[0-9A-F]+|[0-9]+)$', number)) and bin(int(number, 0)).count('1') == 1


def read_constants(source):
    """Return the #define lines without parameters as (line, name, value)."""
    matches = [(number, re.match(r'^\s*#\s*define (\w+) +(\S.*?)\s*$', line)) for number, line in enumerate(source.code_lines, 1)]
    # the text of a literal is blank in the code view, so its value comes from the line itself
    return [(number, match.group(1), re.match(r'^\s*#\s*define \w+ +(.*?)\s*(//.*)?$', source.get_line(number)).group(1))
            for number, match in matches if match is not None]


def check_lists_of_constants(source, add):
    """Check that the results of a function and the bits of a set are an enum and no list of #define."""
    groups = []
    for number, name, value in read_constants(source):
        word = name.split('_')[0]
        if not groups or groups[-1][-1][0] != number - 1 or groups[-1][-1][1] != word:
            groups.append([])
        groups[-1].append((number, word, value.strip('()')))
    for group in groups:
        values = [value for _, _, value in group]
        if len(group) < 2:
            continue
        if values in ([str(sign * index) for index in range(len(values))] for sign in (1, -1)):
            add(group[0][0], 'C-903', 'results as a list of #define, write an enum')
        elif all(re.match(r'^(0x[0-9A-F]+|1U? << [0-9]+)$', value) for value in values) and [
                1 << index for index in range(len(values))] == [
                    1 << int(value.split()[-1]) if '<<' in value else int(value, 16) for value in values]:
            add(group[0][0], 'C-412', 'flags as a list of #define, write an enum')


def check_settings(source, add):
    """Check that every group of the settings stands under its block comment."""
    if os.path.basename(source.relative_path) != SETTINGS_HEADER:
        return
    guard = source.get_line(2)
    for number, line in enumerate(source.code_lines, 1):
        above = source.get_line(number - 1)
        if re.match(r'^\s*#\s*define\b', line) and line.strip() != guard.strip() and above.strip() != '*/' and not re.match(
                r'^\s*#\s*define\b', above):
            add(number, 'C-910', 'group of settings without a block comment above it')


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


def check_constant_comments(source, items, add):
    """Check that every constant and every variable outside the functions has its comment behind it, a table may have it above."""
    is_directive = False
    for number, line in enumerate(source.code_lines, 1):
        if not is_directive and re.match(r'^\s*#\s*define \w+ +\S', line) and '//' not in source.get_line(number):
            add(number, 'C-909', 'constant without a comment behind it')
        is_directive = line.rstrip().endswith('\\')
    for item in items:
        if item.is_type() or item.get_function() is not None or re.match(r'^(typedef|extern)\b', item.head):
            continue
        above = source.get_line(item.first_line - 1).lstrip()
        is_long = item.last_line > item.first_line or '[' in item.head
        if '//' not in source.get_line(item.first_line) and not (is_long and above.startswith(('//', '*/'))):
            add(item.first_line, 'C-909', 'constant or variable without a comment behind it')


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


def read_kinds(root, project):
    """Return the kinds of the members and of the results of the functions of a project.

    A kind is number, bool, enum, pointer or other, a name with two kinds has None."""
    members, results = {}, {}

    def keep(kinds, name, words, stars):
        """Remember a kind, a name with two kinds has none."""
        words = re.sub(r'\b(static|inline|extern) ', '', words.strip())
        kind = ('pointer' if stars else 'number' if NUMBER_TYPE.match(words) else 'bool' if re.match(r'^(const )?bool$', words)
                else 'enum' if ENUM_TYPE.match(words) else 'other')
        kinds[name] = kind if kinds.get(name, kind) == kind else None

    shared = os.path.relpath(find_shared_folder(root), root)
    for source in read_sources(root, project) + (read_sources(root, shared) if shared != '.' else []):
        for item in read_items(source):
            function = item.get_function()
            if function is not None:
                keep(results, function.group('name'), function.group('type').replace('*', ' '), '*' in function.group('type'))
            for member in re.finditer(r'(?m)^\s+(?P<type>(?:\w+ )+)(?P<stars>\**)(?P<name>\w+)(?P<brackets>\[[^;]*)?;',
                                      item.body if re.match(r'^(struct|union)\b', item.get_head()) else ''):
                keep(members, member.group('name'), member.group('type'), member.group('stars') or member.group('brackets'))
    return members, results


@functools.lru_cache(maxsize=None)
def get_kinds(root, project):
    """Return the kinds of a project, they are read once."""
    return read_kinds(root, project)


@functools.lru_cache(maxsize=None)
def read_enum_values(root, project):
    """Return the names of the values of a project's enums, without those that count the lines of a table: they are an index too."""
    shared, values = os.path.relpath(find_shared_folder(root), root), set()
    for source in read_sources(root, project) + (read_sources(root, shared) if shared != '.' else []):
        for item in read_items(source):
            names = re.findall(r'(?m)^\s+([A-Z]\w*)(?: = [^,]+)?,?\s*$', item.body) if re.match(r'^enum\b', item.get_head()) else []
            values.update(names if not any(name.endswith('_COUNT') for name in names) else ())
    return values


def check_kept_answers(source, item, add):
    """Check that what a function returned is not kept in a variable with the name answer."""
    for number in range(item.body_line + 1, item.last_line):
        if re.match(r'^\s+(?:const )?(?:enum )?\w+ answer = \w+\(', source.get_code_line(number)):
            add(number, 'C-513', 'what a function returns is its result, not its answer')


def check_kept_enums(root, source, item, add):
    """Check that the value of an enum is kept in a variable of this enum and not in an int."""
    project = '/'.join(source.relative_path.split('/')[:2])
    number = item.body_line + 1
    while number < item.last_line:
        first_line = number
        if source.get_code_line(number).strip() == '':
            number += 1
            continue
        text, number = read_statement(source, number, item.last_line)
        match = KEPT_INT.match('    ' + ' '.join(text.split()))
        if match is None or (match.group('call') and strip_brackets(match.group('call')) == match.group('call')):
            continue
        is_enum = (get_kinds(root, project)[1].get(match.group('value')) == 'enum' if match.group('call')
                   else match.group('value') in read_enum_values(root, project))
        if is_enum:
            add(first_line, 'C-414', 'the int %s holds the value of an enum' % match.group('name'))


def strip_brackets(text):
    """Return a condition without the brackets around all of it."""
    text = text.strip()
    while text.startswith('('):
        depth = 0
        for index, character in enumerate(text):
            depth += {'(': 1, ')': -1}.get(character, 0)
            if depth == 0:
                break
        if index != len(text) - 1:
            break
        text = text[1:-1].strip()
    return text


def list_asked_parts(condition):
    """Return the parts of a condition between && and || without their brackets and without a ! in front."""
    condition = strip_brackets(condition)
    for sign in ('||', '&&'):
        parts = split_condition(condition, sign)
        if len(parts) > 1:
            return [one for part in parts for one in list_asked_parts(part)]
    return list_asked_parts(condition[1:]) if condition.startswith('!') else [condition]


def list_conditions(statement):
    """Return what a statement asks: the condition of if, while and for, the one before ?, and a value with !, && or ||."""
    match = re.match(r'^(?:\} else )?(if|while|for) \((.*)\)\s*\{?$', statement)
    if match:
        parts = match.group(2).split(';')
        return [match.group(2)] if match.group(1) != 'for' else parts[1:2] if len(parts) == 3 and parts[1].strip() else []
    match = re.match(r'^(?:return |[^=]*[^=!<>+*/%&|^-]= )(.*);$', statement)
    if match is None:
        return []
    value = match.group(1)
    chosen = split_condition(value, '?')
    if len(chosen) > 1:
        return chosen[:1]
    return [value] if value.startswith('!') or any(len(split_condition(value, sign)) > 1 for sign in ('&&', '||')) else []


def check_asked_values(root, source, item, add):
    """Check that a call, a member and a mask in a condition are compared, when they are no bool."""
    if os.path.basename(source.relative_path) == TEST_HEADER:
        return
    members, results = get_kinds(root, '/'.join(source.relative_path.split('/')[:2]))
    number = item.body_line + 1
    while number < item.last_line:
        first_line = number
        if source.get_code_line(number).strip() == '':
            number += 1
            continue
        text, number = read_statement(source, number, item.last_line)
        for part in [part for condition in list_conditions(' '.join(text.split())) for part in list_asked_parts(condition)]:
            call = re.match(r'^(\w+)\((.*)\)$', part)
            member = re.match(r'^[\w.>\[\]-]*(?:\.|->)(\w+)$', part)
            kind = None
            if call and strip_brackets(part[len(call.group(1)):]) != part[len(call.group(1)):]:
                kind = 'number' if call.group(1) in NUMBER_FUNCTIONS else results.get(call.group(1))
            elif member:
                kind = members.get(member.group(1))
            elif re.search(r' (?:&|%) ', part) and not re.search(r' (?:[=!<>]=|[<>]) ', part):
                kind = 'number'
            if kind in ('number', 'pointer'):
                add(first_line, 'C-613', '%s that is not compared with %s: %s' % (kind, 'NULL' if kind == 'pointer' else 'a number', part))


def check_handed_back(source, item, add):
    """Check the words above the block that writes the results through the last parameters: hand the sum back."""
    function = item.get_function()
    names = re.findall(r'\*(\w+)(?=,|$)', function.group('parameters'))
    if function.group('type').replace('static ', '').strip() != 'bool' or not names:
        return
    for number in range(item.body_line + 1, item.last_line):
        if not re.match(r'^    // ', source.get_line(number)):
            continue
        end = next(row for row in range(number + 1, item.last_line + 1) if source.get_line(row).strip() in ('', '}'))
        block = [source.get_code_line(row).rstrip() for row in range(number + 1, end)]
        if block and all(re.match(r'^    \*(%s) = [^;]*;$' % '|'.join(names), line) for line in block) and re.match(
                r'^    return true;$', source.get_code_line(end + 2).rstrip()) and not re.match(r'^    // hand .* back$', source.get_line(number)):
            add(number, 'C-513', 'the result goes to the caller, say: // hand the %s back' % names[-1])


def check_result(source, item, add):
    """Check that the result of a function stands in a last block of its own, under a comment.

    A body that is only a return needs none, and a label may stand above the return."""
    name = item.get_function().group('name')
    numbers = range(item.body_line + 1, item.last_line)
    starts = [number for number in numbers if re.match(r'^    [^\s})]', source.get_code_line(number))]
    last = starts[-1] if starts else item.last_line
    if CONVERTER.match(name) or len(starts) < 2 or not re.match(r'^\s*return [^;]', source.get_code_line(last)):
        return
    if name == 'main' and re.match(r'^\s*return [01];', source.get_code_line(last)):
        return
    if re.match(r'^\w+:$', source.get_code_line(last - 1).rstrip()):
        return
    if source.get_code_line(last - 1).strip() != '' or source.get_line(last - 1) == '':
        add(last, 'C-510', 'the result does not stand in a block of its own with a comment')


def check_length(item, add):
    """Check that a function is short."""
    count = item.last_line - item.body_line - 1
    if count > FUNCTION_LINES:
        add(item.first_line, 'C-617', 'function of %d lines, at most %d' % (count, FUNCTION_LINES))


def check_numbers(source, item, add):
    """Check that a calculation and a return hold no number without a name, the data between braces are free."""
    if is_test_file(source.relative_path):
        return
    is_data = False
    for number in range(item.body_line + 1, item.last_line):
        line = source.get_code_line(number)
        if is_data:
            is_data = re.match(r'^\s*\};', line) is None
            continue
        is_data = re.search(r'= \{\s*$', line) is not None
        line = re.sub(r'= \{.*\}', '', line)
        found = [match.group(1) for pattern in (CALCULATION, CALCULATED, RETURNED) for match in pattern.finditer(line)]
        for value in found:
            if (int(value, 16) if value.startswith('0x') else float(value)) not in KNOWN_NUMBERS:
                add(number, 'C-611', 'number without a name in a calculation or a return: %s' % value)


def check_choices(source, item, add):
    """Check that ?: chooses a value, and that nobody writes a minimum or maximum with it."""
    number = item.body_line + 1
    while number < item.last_line:
        first_line = number
        text, number = read_statement(source, number, item.last_line)
        statement, depth = ' '.join(text.split()), 0
        for index, character in enumerate(statement):
            depth += {'(': 1, '[': 1, ')': -1, ']': -1}.get(character, 0)
            if character == '?' and depth == 0:
                if not re.search(r'(^| )return |[^=!<>]=( |$)', statement[:index]):
                    add(first_line, 'C-609', '?: that does something, only a value may be chosen')
                break
        for match in re.finditer(r'(?P<left>[\w.>-]+) [<>]=? (?P<right>[\w.>-]+) \? (?P<first>[\w.>-]+) : (?P<second>[\w.>-]+)', statement):
            if {match.group('left'), match.group('right')} == {match.group('first'), match.group('second')}:
                add(first_line, 'C-609', 'minimum or maximum by hand, write a small function')


def check_value_blocks(source, item, add):
    """Check that a value and its check are one block: no blank line and no comment between them."""
    for number in range(item.body_line + 3, item.last_line):
        first = number - 3
        while first > item.body_line + 1 and re.match(r'^\s*(fclose|free\w*)\([^()]*\);$', source.get_code_line(first).rstrip()):
            first -= 1
        if (not re.match(r'^\s*if \(', source.get_code_line(number)) or not source.get_line(number - 1).lstrip().startswith('//')
                or source.get_line(number - 2) != '' or not source.get_code_line(first).rstrip().endswith(';')):
            continue
        while first - 1 > item.body_line and re.search(r'[^;{}\s]\s*$', source.get_code_line(first - 1)):
            first -= 1
        match = re.match(DECLARATION + r'(?P<name>\w+)(\[[^=]*\])? =', source.get_code_line(first))
        condition, _ = read_statement(source, number, item.last_line)
        names = set(re.findall(r'(?<![\w.>])[a-z]\w*\b(?!\()', condition)) - {'if', 'true', 'false', 'sizeof'}
        if match is not None and names == {match.group('name')}:
            add(number, 'C-616', 'the check does not stand in the block of its value %s' % match.group('name'))


def split_condition(condition, sign):
    """Return the parts of a condition between && or || that stand outside of its brackets."""
    parts, depth, start, index = [], 0, 0, 0
    while index < len(condition):
        depth += {'(': 1, '[': 1, ')': -1, ']': -1}.get(condition[index], 0)
        if depth == 0 and condition.startswith(sign, index):
            parts.append(condition[start:index].strip())
            index += len(sign)
            start = index
            continue
        index += 1
    return parts + [condition[start:].strip()]


def check_requirements(source, item, add):
    """Check that a check that leaves early asks for one thing: two values with || are two checks, a range of one value is one."""
    for number in range(item.body_line + 1, item.last_line):
        match = re.match(r'^(\s+)if \(', source.get_code_line(number))
        if match is None:
            continue
        statement, following = read_statement(source, number, item.last_line)
        end = next((row for row in range(following, item.last_line + 1) if source.get_code_line(row).startswith(match.group(1) + '}')), following)
        if not re.match(r'^\s*(return\b.*|break|continue|goto \w+);$', source.get_code_line(end - 1).rstrip()):
            continue
        parts = split_condition(re.sub(r'^\s*if \((.*)\)\s*\{\s*$', r'\1', ' '.join(statement.split())), '||')
        values = {re.split(r' (?:[=!<>]=|[<>]) ', part)[0].lstrip('!') for part in parts}
        # a search that accepts one word or another asks for one thing: line == "n" || line == "north"
        is_match = all(re.search(r' == (?!NULL\b)', part) for part in parts)
        if len(values) > 1 and not is_match:
            add(number, 'C-606', 'one check for two requirements: %s' % ' and '.join(sorted(values)))


def check_work_below(source, item, add):
    """Check that a blank line stands below a check that leaves, and that a check that reports an error leaves when work follows."""
    if CONVERTER.match(item.get_function().group('name')):
        return
    for number in range(item.body_line + 1, item.last_line):
        match = re.match(r'^(\s+)if \(', source.get_code_line(number))
        end = next((row for row in range(number + 1, item.last_line) if source.get_code_line(row).rstrip() == match.group(1) + '}'), 0) if match else 0
        if not end:
            continue
        following, leaves = source.get_code_line(end + 1).strip(), LEAVING.match(source.get_code_line(end - 1)) is not None
        if leaves and following not in ('', '}') and source.get_line(end + 1) != '' and following != 'return 0;':
            add(end + 1, 'C-606', 'the work stands directly below the check, a blank line and a comment stand between them')
        next_line = next((source.get_code_line(row) for row in range(end + 1, item.last_line + 1) if source.get_code_line(row).strip()), '}')
        is_report = any(re.match(r'^%s    fprintf\(stderr\b' % match.group(1), source.get_code_line(row)) for row in range(number + 1, end))
        if is_report and not leaves and next_line.startswith(match.group(1)) and not re.match(r'^\s*return\b', next_line):
            add(number, 'C-606', 'a check that reports an error leaves, the work stands below it')


def check_early_leaving(source, item, add):
    """Check that no else only leaves the function, and that the work of a function does not stand inside its last check."""
    for number in range(item.body_line + 1, item.last_line):
        line = source.get_code_line(number).rstrip()
        match = re.match(r'^(\s+)(?:\} )?else \{$', line)
        if match and re.match(r'^\s*(return\b.*|break|continue);$', source.get_code_line(number + 1).rstrip()) and source.get_code_line(
                number + 2).rstrip() == match.group(1) + '}':
            add(number, 'C-606', 'else that only leaves, its check comes first')

    # a value that was found is used inside of its check, and then it is given back
    lines = [(number, source.get_code_line(number).rstrip()) for number in range(item.body_line + 1, item.last_line)]
    lines = [(number, line) for number, line in lines if line.strip()]
    result = re.match(r'^    return (\w+);$', lines[-1][1]) if lines else None
    if result is None or len(lines) < 3 or lines[-2][1] != '    }':
        return
    first = next((index for index in range(len(lines) - 3, -1, -1) if re.match(r'^    \S', lines[index][1])), None)
    if first is not None and re.match(r'^    if \(%s != (NULL|-1)\) \{$' % result.group(1), lines[first][1]):
        add(lines[first][0], 'C-606', 'the work stands inside of the check, the check comes first and leaves')


def check_input_blocks(source, item, add):
    """Check that a variable into which a check writes is declared in the block of this check."""
    for number in range(item.body_line + 1, item.last_line):
        match = re.match(r'^(\s+)(?!return\b)(?:\w+ )+(\w+) = [^;]*;$', source.get_code_line(number).rstrip())
        if match is None:
            continue
        used = next((row for row in range(number + 1, item.last_line) if re.search(
            r'(?<![\w.>])%s\b' % match.group(2), source.get_code_line(row))), None)
        if used and re.match(r'^\s+if \(.*&%s\b' % match.group(2), source.get_code_line(used)) and any(
                source.get_line(row) == '' for row in range(number, used)):
            add(number, 'C-616', 'the variable %s does not stand in the block of the check that fills it' % match.group(2))


def check_counters(source, item, add):
    """Check that a number of things that a function counts does not have the name of a list."""
    code = [source.get_code_line(number) for number in range(item.body_line + 1, item.last_line)]
    for index, line in enumerate(code):
        match = re.match(r'^\s+(?:for \()?int (\w*(?:%s)) = 0;' % '|'.join(MEASURES), line)
        if match and any(re.search(r'\+\+%s\b|\b%s\+\+|\b%s = %s \+ 1;' % ((match.group(1),) * 4), other) for other in code[index:]):
            add(item.body_line + 1 + index, 'C-809', 'number of things that does not end in Count: %s' % match.group(1))


def check_plural_numbers(root, source, add):
    """Check that a number of things ends in Count: an int with a plural name that is no measure and no set of bits."""
    project = '/'.join(source.relative_path.split('/')[:2])
    bits = set(name for other in read_sources(root, project) for line in other.code_lines
               for name in re.findall(r'\b(?:unsigned int|uint32_t) (\w+)\b', line))
    for number, line in enumerate(source.code_lines, 1):
        for match in re.finditer(r'(?<!unsigned )\b(?:int|long long|int64_t) (?P<name>\w+)(?= =|;|,|\)|$)', line):
            plural = PLURAL.match(match.group('name'))
            if plural and plural.group('word').lower() not in MEASURES and match.group('name') not in bits:
                add(number, 'C-809', 'number of things that does not end in Count: %s' % match.group('name'))


def check_counted_rows(source, add):
    """Check that a test calculates how many rows its table has. The rows of an enum have their count from the enum."""
    names = '|'.join(name for _, name, _ in read_constants(source)) or '-'
    for number, line in enumerate(source.code_lines if is_test_file(source.relative_path) else (), 1):
        if re.search(r'\w\[(%s)\] = \{\s*$' % names, line):
            add(number, 'C-901', 'rows counted by hand, sizeof(texts) / sizeof(texts[0]) calculates their number')


def check_unknown_cases(source, item, add):
    """Check that the UNKNOWN case stands on default at the end of its switch."""
    for number in range(item.body_line + 1, item.last_line):
        if re.match(r'^\s*case \w+_UNKNOWN:', source.get_code_line(number)) and source.get_code_line(number + 1).strip() != 'default: {':
            add(number, 'C-610', 'the UNKNOWN case does not stand on default: {')


def check_branches(source, item, add):
    """Check that a branch with a comment of its own starts on a new line, below this comment."""
    for number in range(item.body_line + 1, item.last_line):
        line = source.get_code_line(number).rstrip()
        match = re.match(r'^(\s*)(\} else\b.*|if \(.*)\{$', line)
        if match is None:
            continue
        if '//' in source.get_line(number)[len(line):]:
            add(number, 'C-512', 'comment behind the start of a branch')
        is_commented = source.get_line(number + 1).lstrip().startswith('//')
        is_free = match.group(2).startswith('}') or not source.get_line(number - 1).lstrip().startswith('//')
        end = next((row for row in range(number + 1, item.last_line)
                    if source.get_code_line(row).startswith(match.group(1) + '}')), number)
        if is_commented and is_free and all(source.get_line(row) != '' for row in range(number, end)):
            add(number, 'C-512', 'the comment of a branch stands inside of it')


def check_trailing_comments(source, item, add):
    """Check that behind the code of a function stand comments only for the rows of a table."""
    for number in range(item.body_line + 1, item.last_line):
        code = source.get_code_line(number).rstrip()
        rest = source.get_line(number)[len(code):].strip()
        if (code.endswith((';', '{', '}')) and rest.startswith('//') and not DIRECTIVE_COMMENT.match(rest[2:])
                and not re.match(r'^\s*(\} else\b|if \(|#|\{.*\}$)', code)):
            add(number, 'C-511', 'comment behind a statement')


def check_body(source, item, add):
    """Check the statements of one function."""
    lines = [(number, source.get_code_line(number)) for number in range(item.body_line, item.last_line + 1)]
    lines = [(number, line) for number, line in lines if line.strip() and not line.lstrip().startswith('#')]
    for number, line in lines[1:]:
        is_free = CONVERTER.match(item.get_function().group('name')) or re.match(r'^    return\b', line)
        if source.get_line(number - 1).strip() == '' and not is_free and not re.match(r'^\s*(case\b.*|default\s*):', line):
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
        if re.search(r';$| = |^\w+\(.*\)$', text):
            add(comment.first_line, 'C-514', 'comment that is code')
        elif text.startswith('check if '):
            add(comment.first_line, 'C-513', 'check if, say what must be true')
        elif re.search(r'[.:?!]$', text) and 'http' not in text:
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


def is_result_called_answer(source, number, text):
    """Tell whether a // comment calls the result of a function an answer. A message, a typed answer and the game may say answer."""
    if re.match(r'^\s*#', source.get_line(number)) or not re.search(r'\b(?:the|this|an) answer\b|^answer (?:that|of|for)\b', text):
        return False
    code = '\n'.join(source.code_lines)
    return not re.search(r'\banswer\b|\b(?:scanf|fgets|readLine)\(', code)


def check_words(source, add):
    """Check the words of the comments that a tool can know: no label above a check, the file that is closed, and one word for the result."""
    is_test = is_test_file(source.relative_path)
    for comment in source.comments:
        lines = [(comment.first_line, comment.text.strip())] if comment.kind == 'line' else [
            (number, source.get_line(number).strip(' *')) for number in range(comment.first_line + 1, comment.last_line)]
        for number, text in lines:
            if comment.kind == 'block' and re.search(r'\b[Tt]he answer (?:says|is)\b', text):
                add(number, 'C-513', 'what a function returns is its result')
            if comment.kind == 'block' and FAILURE.search(text):
                add(number, 'C-513', 'a failure has one sentence: The result is false when ...')
            if comment.kind == 'line' and is_result_called_answer(source, comment.first_line, text):
                add(number, 'C-513', 'what a function returns is its result')
            if comment.kind == 'line' and text.startswith('check for '):
                add(number, 'C-513', 'check for, say what is looked at: // check the word back')
            if comment.kind == 'line' and re.match(r'^(?:first|second|third|fourth|last): ', text):
                add(number, 'C-513', 'comment with a number in front, it says only what is done or must be true')
        if comment.kind != 'line' or not comment.alone:
            continue
        text, following = lines[0][1], source.get_code_line(comment.first_line + 1).strip()
        end = next((row for row in range(comment.first_line + 1, len(source.lines) + 1) if source.get_line(row).strip() in ('', '}')), comment.first_line)
        block = [source.get_code_line(row) for row in range(comment.first_line + 1, end)]
        is_data = any(re.search(r'\] = \{(?!0\})', line) for line in block)
        if (is_test and any(TEST_CHECK.match(line) for line in block) and not is_data and (LABEL_START.match(text) or ', ' in text)
                and not ORDER.match(text) and not VERB.search(text)):
            add(comment.first_line, 'C-513', 'label above a check, say what is checked: // check %s' % text)
        if re.match(r'^fclose\(', following) and not re.search(r'\bclose|\bclean up\b', text):
            add(comment.first_line, 'C-506', 'the comment does not say that the file is closed, this step is a block of its own')
        for row in range(comment.first_line + 1, end - 1):
            if re.match(r'^\s*fclose\(\w+\);', source.get_code_line(row)) and re.match(r'^\s*printf\(', source.get_code_line(row + 1)):
                add(row + 1, 'C-506', 'closing the file and showing something are two steps, each is a block of its own')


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
            elif not match.group(1).rstrip().endswith('.'):
                add(number, 'C-501', 'sentence without a full stop')
            elif not re.match(r'^[A-Z0-9]', match.group(1)):
                add(number, 'C-501', 'sentence that does not start with a capital letter')
            elif TWO_SENTENCES.search(match.group(1)):
                add(number, 'C-501', 'two sentences on one line')


def check_header_comments(source, items, add):
    """Check that // lines stand in a header only above a forward declaration."""
    if not source.relative_path.endswith('.h'):
        return
    bodies = [range(item.body_line, item.last_line) for item in items if item.body_line and item.get_function() is not None]
    for comment in source.comments:
        if comment.kind == 'line' and comment.alone and not any(comment.first_line in body for body in bodies) and not re.match(
                r'^(struct|union|enum) \w+;$', source.get_line(comment.first_line + 1)):
            add(comment.first_line, 'C-312', '// in a header that stands above no forward declaration')


def check_comment_places(source, items, add):
    """Check the shape of a block comment, the blank line above a // comment and the comment of the first block."""
    for comment in source.comments:
        indentation = re.match(r'^\s*', source.get_line(comment.first_line)).group(0)
        for number in range(comment.first_line + 1, comment.last_line + 1) if comment.kind == 'block' and comment.alone else ():
            if not source.get_line(number).startswith(indentation + ' *'):
                add(number, 'C-501', 'the star does not stand below the first one')
        if comment.kind == 'line' and comment.alone and re.match(r'^#\s*define\b', source.get_line(comment.first_line - 1)):
            add(comment.first_line, 'C-503', 'comment follows a #define without a blank line')

    # a function of several blocks has a comment at the first one too, and so has one that only gives a member
    for item in items:
        if item.get_function() is None or not item.body_line:
            continue
        first_line = item.body_line + 1
        has_blocks = any(source.get_line(number) == '' and re.match(r'^ {4}\S', source.get_line(number + 1))
                         for number in range(first_line, item.last_line))
        is_converter = CONVERTER.match(item.get_function().group('name'))
        is_getter = re.match(r'^    return \w+(->|\.)[\w.>-]+;$', source.get_code_line(first_line).rstrip()) is not None
        if is_getter:
            add(first_line, 'C-506', 'getter without its comment, // expose the level')
        if has_blocks and not is_converter and source.get_code_line(first_line).strip() != '':
            add(first_line, 'C-506', 'the first of several blocks has no comment')


def check_inner_blocks(source, item, add):
    """Check that the body of a loop or a branch with several blocks has a comment at its first one too."""
    for number in range(item.body_line + 1, item.last_line):
        match = re.match(r'^(\s+)(?:\} else\b|if \(|else\b|for \(|while \()', source.get_code_line(number))
        if match is None:
            continue
        opening = next((row for row in range(number, item.last_line) if source.get_code_line(row).rstrip().endswith('{')), item.last_line)
        end = next((row for row in range(opening + 1, item.last_line) if source.get_code_line(row).startswith(match.group(1) + '}')), opening)
        has_blocks = any(source.get_line(row) == '' and re.match(r'^%s    \S' % match.group(1), source.get_line(row + 1))
                         for row in range(opening + 1, end))
        if has_blocks and source.get_code_line(opening + 1).strip() != '':
            add(opening + 1, 'C-506', 'the first of several blocks inside a loop or a branch has no comment')


def list_output(source):
    """Return the numbers of the lines that write to the terminal."""
    return [number for number, line in enumerate(source.code_lines, 1) if re.search(
        r'\b(v?printf|puts|putchar|perror)\(|\bf(v?printf|puts|putc|write|flush)\(.*\b(stdout|stderr)\b', line)]


def check_output(root, source, add):
    """Check that a source with a header does not talk to the user, when another file of its program does it already."""
    if source.relative_path.endswith('.h') or is_test_file(source.relative_path) or get_own_header(source) is None:
        return
    numbers = list_output(source)
    others = [other for other in read_sources(root, '/'.join(source.relative_path.split('/')[:2])) if other.relative_path.endswith('.c')
              and other.relative_path != source.relative_path and not is_test_file(other.relative_path)] if numbers else []
    programs = [other for other in others if re.search(r'(?m)^int main\(', '\n'.join(other.code_lines))]
    if programs and not any(list_output(other) for other in others):
        return
    for number in numbers:
        add(number, 'C-905', 'output to the terminal in a source with a header')


def list_messages(source):
    """Return the texts that a source prints as (line, whether they are errors, text), a text that has a name stands for this name."""
    text, code = '\n'.join(source.lines), '\n'.join(source.code_lines)
    names = {name: value for _, name, value in read_constants(source)}
    found = []
    for match in re.finditer(r'\b(?:printf\(|fprintf\((stdout|stderr),\s*)(?P<text>"|\w+)', code):
        start = match.start('text')
        literal = text[start:find_quoted_end(text, start, '"')] if match.group('text') == '"' else names.get(match.group('text'), '')
        if literal.startswith('"'):
            found.append((code.count('\n', 0, start) + 1, match.group(1) == 'stderr', literal[1:-1], match.group('text') != '"'))
    return found


def check_messages(source, add):
    """Check that a sentence for the user stands once, and that an error is a sentence: capital letter and full stop."""
    seen, similar = {}, {}
    named = {re.sub(r'\\n$', '', value.strip('"')): name for _, name, value in read_constants(source) if value.startswith('"')}
    for number, is_error, text, has_name in list_messages(source):
        words = re.sub(r'\\n$', '', text)
        is_usage = re.match(r'^(Use|Usage): ', words) is not None
        if (words.endswith(('.', '?', '!')) and ' ' in words or is_usage) and not has_name:
            if words in named:
                add(number, 'C-911', 'the same sentence as %s, which gives it to both' % named[words])
            if words in seen:
                add(number, 'C-911', 'the same sentence as in line %d, a constant gives it to both' % seen[words])
            seen.setdefault(words, number)
        if is_error and not is_usage:
            other = similar.setdefault(ARTICLE.sub('', words.lower()), (number, words))
            if other[1] != words:
                add(number, 'C-912', 'the same thing in other words than in line %d' % other[0])
        if is_error and not is_usage and (re.match(r'^[a-z]', words) or not re.search(r'[.?!]$', words)):
            add(number, 'C-912', 'an error is a sentence with a capital letter and a full stop')


def check_format_widths(root, source, add):
    """Check that the width of a text in a format has a note, because it can not take the name of its constant."""
    constants = {}
    for other in read_sources(root, '/'.join(source.relative_path.split('/')[:2])):
        for _, name, value in read_constants(other):
            constants.setdefault(value, set()).add(name)
    for number, line in enumerate(source.lines, 1):
        for width in set(re.findall(r'%([0-9]+)(?:s|\[)', line)) if re.search(r'\b[fs]?scanf\(', line) else ():
            names = constants.get(str(int(width) + 1), ())
            start = next((row for row in range(number, 0, -1) if source.get_line(row).startswith('{')), number)
            notes = ' '.join(source.get_line(row) for row in range(start, number) if source.get_line(row).lstrip().startswith('// NOTE: '))
            if not any(re.search(r'\b%s - 1\b' % name, notes) for name in names):
                add(number, 'C-901', 'the width %s of the format has no note that names its constant' % width)


def check_rooms(source, sources, add):
    """Check that the size of a text says how many characters have room."""
    code = '\n'.join('\n'.join(other.code_lines) for other in sources)
    for number, name, value in read_constants(source):
        is_text = re.search(r'(?<!unsigned )\bchar \w+(?:\[\w*\])?\[%s\]' % name, code) or re.search(
            r'\bchar \*(\w+) = (?:NULL;(?:.|\n)*\1 = )?malloc\(%s\)' % name, code)
        if name.endswith('_SIZE') and is_text and re.match(r'^[0-9]+$', value):
            rooms = [text % (int(value) - places) for places, text in ROOMS]
            if not any(room in source.get_line(number) for room in rooms):
                add(number, 'C-909', 'the comment does not say %s' % rooms[0])


def check_new_types(source, items, add):
    """Check that a file with <stdint.h> has no unsigned int and no long long of its own."""
    if not re.search(r'(?m)^#include <(stdint|inttypes)\.h>', source.text):
        return
    unions = [range(item.body_line, item.last_line) for item in items if item.body_line and item.get_head().startswith('union ')]
    for number, line in enumerate(source.code_lines, 1):
        if re.search(r'(^\s*(static )?|[(,] ?)(const )?(unsigned int|long long) \**\w', line) and not re.search(
                r'= strtoll\(', line) and not any(number in union for union in unions):
            add(number, 'C-806', 'unsigned int or long long beside uint32_t and int64_t')


def check_tested_values(root, source, add):
    """Check that the tested value stands first in CHECK_INT and CHECK_TEXT, and that a bool is no number for them."""
    text = '\n'.join(source.code_lines)
    members, results = get_kinds(root, '/'.join(source.relative_path.split('/')[:2]))
    for match in CHECK_CALL.finditer(text):
        depth, end = 1, match.end()
        while end < len(text) and depth > 0:
            depth += {'(': 1, ')': -1}.get(text[end], 0)
            end += 1
        arguments = split_arguments(text[match.end():end - 1])
        is_fixed = [re.search(r'[a-z]', re.sub(r"\"[^\"]*\"|'[^']*'|0x\w+|\b(true|false)\b", '', argument)) is None for argument in arguments[:2]]
        if is_fixed == [True, False]:
            add(text.count('\n', 0, match.start()) + 1, 'T-101', 'the tested value is not the first argument')
        for argument in arguments[:2]:
            call, member = re.match(r'^(\w+)\(.*\)$', argument, re.DOTALL), re.match(r'^[\w.>\[\]-]*(?:\.|->)(\w+)$', argument)
            if (argument in ('true', 'false') or (call and results.get(call.group(1)) == 'bool')
                    or (member and members.get(member.group(1)) == 'bool')):
                add(text.count('\n', 0, match.start()) + 1, 'T-111', 'yes or no as a number, CHECK_TRUE checks a condition')
                break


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
    check_file(root, source, add)
    check_includes(root, source, add)
    check_undefined_names(source, add)
    check_include_order(source, add)
    check_needed_headers(source, add)
    public_names = read_public_names(root, source)
    check_functions(source, items, public_names, add)
    check_converters(items, add)
    check_order(root, source, items, add)
    check_test_order(source, items, add)
    check_variables(source, items, public_names, add)
    check_types(source, items, add)
    check_type_comments(source, items, add)
    check_constants(source, items, add)
    check_constant_comments(source, items, add)
    check_lists_of_constants(source, add)
    check_settings(source, add)
    for item in items:
        if item.body_line and item.get_function() is not None:
            check_allocations(source, item, add)
            check_body(source, item, add)
            check_result(source, item, add)
            check_length(item, add)
            check_numbers(source, item, add)
            check_choices(source, item, add)
            check_value_blocks(source, item, add)
            check_requirements(source, item, add)
            check_input_blocks(source, item, add)
            check_inner_blocks(source, item, add)
            check_unknown_cases(source, item, add)
            check_branches(source, item, add)
            check_trailing_comments(source, item, add)
            check_conditions(source, item, add)
            check_asked_values(root, source, item, add)
            check_kept_enums(root, source, item, add)
            check_kept_answers(source, item, add)
            check_early_leaving(source, item, add)
            check_work_below(source, item, add)
            check_handed_back(source, item, add)
            check_counters(source, item, add)
            check_found_values(root, source, item, add)
    check_line_comments(source, add)
    check_words(source, add)
    check_block_comments(source, add)
    check_comment_places(source, items, add)
    check_header_comments(source, items, add)
    check_output(root, source, add)
    check_messages(source, add)
    check_format_widths(root, source, add)
    check_plural_numbers(root, source, add)
    check_counted_rows(source, add)
    check_rooms(source, read_sources(root, '/'.join(path.split('/')[:2])), add)
    check_new_types(source, items, add)
    check_tested_values(root, source, add)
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
    has_folders = path.startswith('case-studies/') or any(file.startswith(('include/', 'src/', 'tests/')) for file in files)
    for file in files:
        inner = '%s/%s' % (path, file)

        # a file with another ending is not checked, so it is not allowed
        if file.endswith(FOREIGN_ENDINGS):
            add(inner, 1, 'C-203', 'a C file ends in .h or .c')
        if has_folders and re.match(r'^([A-Z]\w*\.c|test_\w+\.c|\w+\.h)$', file):
            add(inner, 1, 'C-201', 'a case study and a project with folders have this file in include/, src/ or tests/')
        if is_declaring_header(file) and os.path.basename(file)[:-2] + '.c' not in sources:
            if any(item.get_function() is not None for item in read_items(Source(os.path.join(root, inner), inner))):
                add(inner, 1, 'C-202', 'header without its source file')


def read_sources(root, path):
    """Return the headers and sources of a project."""
    sources = []
    for parent, names, files in os.walk(os.path.join(root, path)):
        names[:] = sorted(name for name in names if not re.match(r'^(\..*|build(-.*)?)$', name))
        for name in sorted(files):
            if name.endswith(('.h', '.c')):
                full_path = os.path.join(parent, name)
                sources.append(Source(full_path, os.path.relpath(full_path, root).replace(os.sep, '/')))
    return sources


def check_program(root, path, add):
    """Check a project as a whole: a constant stands in one place, and what calculates has a test."""
    sources = read_sources(root, path)
    tests = [source for source in sources if is_test_file(source.relative_path)]

    # two programs of one folder may have the same constant, the files of one program share it
    seen = {}
    for source in sources:
        if source in tests:
            continue
        is_program = re.search(r'(?m)^int main\(', '\n'.join(source.code_lines)) is not None
        for number, name, value in read_constants(source):
            others = seen.setdefault((name, value), [])
            if any(other != source.relative_path and not (is_program and is_other_program) for other, is_other_program in others):
                add(source.relative_path, number, 'C-910', 'the same constant as in %s, one header gives it to both' % others[0][0])
            others.append((source.relative_path, is_program))

    # two programs of one folder take the same struct from a header
    types = {}
    for source in sources:
        for item in read_items(source) if source not in tests else ():
            if re.match(r'^(struct|union|enum) \w+$', item.get_head()) and item.body_line:
                other = types.setdefault((item.get_head(), ' '.join(item.body.split())), source.relative_path)
                if other != source.relative_path:
                    add(source.relative_path, item.first_line, 'C-910', 'the same %s as in %s, one header gives it to both' % (item.get_head(), other))

    # a constant that stands only behind its #define, a guard has no value and is no constant
    code = '\n'.join('\n'.join(source.code_lines) for source in sources)
    for source in sources if not SHARED_FOLDER.match(path) else ():
        for number, name, _ in read_constants(source):
            if len(re.findall(r'\b%s\b' % name, code)) == 1:
                add(source.relative_path, number, 'C-617', 'constant that nobody uses')

    # the lecture of the test header is the first one whose programs have tests
    number = re.match(r'^lectures/([0-9]{3})_', path)
    first = re.match(r'^([0-9]{3})_', os.path.basename(find_shared_folder(root)))
    if SHARED_FOLDER.match(path) or first is None or number and int(number.group(1)) < int(first.group(1)):
        return
    has_result = any(item.get_function() is not None and item.get_function().group('type').strip() != 'void'
                     for source in sources if source.relative_path.endswith('.h') and source not in tests for item in read_items(source))
    if has_result and not tests:
        add(path, 0, 'T-109', 'functions with a result and no test')


def check_readme(root, path, is_shared, add):
    """Check that the README.md of a folder says how to build and to run the program and what it prints."""
    path = '%s/README.md' % path
    if not os.path.isfile(os.path.join(root, path)):
        add(os.path.dirname(path), 0, 'C-216', 'folder without README.md')
        return
    with open(os.path.join(root, path), encoding='utf-8', errors='replace') as file:
        lines = file.read().split('\n')
    parts, is_block = [], False
    for number, line in enumerate(lines, 1):
        if line.startswith('```'):
            is_block = not is_block
        elif not is_block and line.startswith('## '):
            parts.append(line)
        elif not is_block and not line.startswith('    ') and len(line) > README_LINE:
            add(path, number, 'C-216', 'line of %d characters, at most %d' % (len(line), README_LINE))
        if is_block or line.startswith(('    ', '```')):
            continue
        if line.count('`') % 2 != 0:
            add(path, number, 'C-216', 'code between ` that goes on in the next line')
        above = lines[number - 2] if number > 1 else ''
        if LIST_MARK.match(line) and above.strip() and not LIST_MARK.match(above) and not above.startswith('  '):
            add(path, number, 'C-216', 'line of a text that Markdown reads as a list')
    if not is_shared and [part for part in parts if part in README_PARTS] != list(README_PARTS):
        add(path, 1, 'C-216', 'the parts are not %s' % ', '.join(README_PARTS))


def check_projects(root, folders):
    """Check the folders of the projects, return the findings as (path, line, rule, message)."""
    findings = []

    def add(path, number, rule, message):
        findings.append((path, number, rule, message))

    for folder in folders:
        pattern = LECTURE_NAME if folder == LECTURE_FOLDER else r'^[a-z][a-z0-9_]*$'
        base = os.path.join(root, folder)
        for name in sorted(os.listdir(base)) if os.path.isdir(base) else ():
            path = '%s/%s' % (folder, name)
            if name == 'README.md':
                continue
            if not os.path.isdir(os.path.join(base, name)):
                add(path, 0, 'C-201', 'file outside the folder of a project')
                continue
            is_shared = SHARED_FOLDER.match(path) is not None
            if not re.match(pattern, name):
                add(path, 0, 'C-201', 'folder name is not %s' % (
                    'NNN_subject in lower case' if folder == LECTURE_FOLDER else 'in lower case'))
            if not is_shared and not os.path.isfile(os.path.join(base, name, 'CMakeLists.txt')):
                add(path, 0, 'C-201', 'project without CMakeLists.txt')
            check_readme(root, path, is_shared, add)
            check_headers(root, path, add)
            check_program(root, path, add)
    return findings
