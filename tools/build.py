"""Build and test the projects in lectures/ and case-studies/ with strict warnings as errors.

    python3 tools/build.py [--compiler NAME] [--build-type TYPE] [--sanitizer KIND] [--changed-since COMMIT] [PROJECT ...]

Without projects everything is built. --changed-since builds only the projects that changed since a commit; a change in
tools/, .github/ or lectures/NNN_common/ and a commit that is not known count as a change of everything.
Compilers: gcc, clang, one version such as gcc-9 or clang-18, and mingw for Windows programs, which are built but not run.
Everything goes to build/, the exit code is 1 when a project fails.
"""

import argparse
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# folders with one project in each folder below them
PROJECT_FOLDERS = ('lectures', 'case-studies')

# a change here changes every project
SHARED_PATHS = re.compile(r'^(tools|\.github|lectures/[0-9]{3}_common)/')

# address also finds undefined behaviour and memory that nobody freed, memory finds values that were never set
SANITIZERS = {'address': '-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -g',
              'memory': '-fsanitize=memory -fno-omit-frame-pointer -g'}


def list_projects():
    """Return the paths of all projects."""
    return ['%s/%s' % (folder, name) for folder in PROJECT_FOLDERS if os.path.isdir(os.path.join(ROOT, folder))
            for name in sorted(os.listdir(os.path.join(ROOT, folder)))
            if os.path.isfile(os.path.join(ROOT, folder, name, 'CMakeLists.txt'))]


def run_git(*words):
    """Return the output lines of a git command, None when it fails."""
    result = subprocess.run(('git', '-C', ROOT) + words, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, check=False)
    return result.stdout.decode('utf-8', 'replace').split('\0') if result.returncode == 0 else None


def list_changed(commit):
    """Return the projects that differ from a commit, with the files that are not committed yet."""
    projects = list_projects()
    if not commit or run_git('cat-file', '-e', commit + '^{commit}') is None:
        return projects
    changed = run_git('diff', '--name-only', '--no-renames', '-z', commit)
    created = run_git('ls-files', '--others', '--exclude-standard', '-z')
    if changed is None or created is None or any(SHARED_PATHS.match(path) for path in changed + created):
        return projects
    return [project for project in projects if any(path.startswith(project + '/') for path in changed + created)]


def get_compiler_options(name):
    """Return the CMake options of a compiler, None for a name that is not known."""
    if name == 'mingw':
        return ['-DCMAKE_TOOLCHAIN_FILE=' + os.path.join(ROOT, 'tools', 'mingw-w64.cmake')]
    return ['-DCMAKE_C_COMPILER=' + name] if re.match(r'^(gcc|clang)(-[0-9]+)?$', name) else None


def run_step(command, directory, log):
    """Run one step and add its output to the log, return whether it worked."""
    result = subprocess.run(command, cwd=directory, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, check=False)
    log.append('$ %s\n%s' % (' '.join(command), result.stdout.decode('utf-8', 'replace')))
    return result.returncode == 0


def build(source, directory, options, jobs, log):
    """Configure and build one project, return whether it worked."""
    os.makedirs(directory, exist_ok=True)
    return (run_step(['cmake', '-S', source, '-B', directory] + options, ROOT, log)
            and run_step(['cmake', '--build', directory, '--parallel', str(jobs)], ROOT, log))


def main():
    """Build the chosen projects and show the result of each."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('projects', nargs='*', metavar='PROJECT', help='for example lectures/001_subject')
    parser.add_argument('--compiler', default='gcc', help='gcc, clang, gcc-9, clang-18, mingw (default: gcc)')
    parser.add_argument('--build-type', default='Debug', choices=('Debug', 'Release'))
    parser.add_argument('--sanitizer', choices=sorted(SANITIZERS), help='memory needs Clang')
    parser.add_argument('--changed-since', metavar='COMMIT', help='only what changed since this commit')
    parser.add_argument('--jobs', type=int, default=min(8, os.cpu_count() or 1), help='default: %(default)s')
    parser.add_argument('--list', action='store_true', help='only show the chosen projects')
    arguments = parser.parse_args()
    options = get_compiler_options(arguments.compiler)
    if options is None:
        parser.error('compiler %s is not known' % arguments.compiler)
    if arguments.sanitizer == 'memory' and not arguments.compiler.startswith('clang'):
        parser.error('only Clang has the memory sanitizer')

    # choose the projects
    projects = [os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, '/') for path in arguments.projects]
    for project in projects:
        if project not in list_projects():
            parser.error('%s is not a project' % project)
    if arguments.changed_since is not None:
        changed = list_changed(arguments.changed_since)
        projects = [project for project in projects or changed if project in changed]
    elif not projects:
        projects = list_projects()
    if arguments.list or not projects:
        print('\n'.join(projects) if projects else 'nothing to build')
        return 0

    # options of every build
    options.append('-DCMAKE_BUILD_TYPE=' + arguments.build_type)
    if shutil.which('ninja'):
        options += ['-G', 'Ninja']
    if arguments.sanitizer:
        options.append('-DCMAKE_C_FLAGS=' + SANITIZERS[arguments.sanitizer])
    name = '-'.join([arguments.compiler, arguments.build_type.lower()] + [arguments.sanitizer] * bool(arguments.sanitizer))
    base = os.path.join(ROOT, 'build', name)

    # build and test every project
    failed = []
    for project in projects:
        directory, log = os.path.join(base, project.replace('/', '-')), []
        works = build(os.path.join(ROOT, project), directory, options + [
            '-DCMAKE_PROJECT_INCLUDE=' + os.path.join(ROOT, 'tools', 'strict_warnings.cmake')], arguments.jobs, log)
        if works and arguments.compiler != 'mingw':
            works = run_step(['ctest', '--output-on-failure'], directory, log)
        print('%s %s' % ('ok    ' if works else 'FAILED', project), flush=True)
        if not works:
            print('\n'.join(log), flush=True)
            failed.append(project)
    print('%s: %d of %d projects work' % (name, len(projects) - len(failed), len(projects)))
    return 1 if failed else 0


if __name__ == '__main__':
    sys.exit(main())
