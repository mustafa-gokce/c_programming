# type the commands of a learner in Windows PowerShell 5.1 and check that they do what they do on Ubuntu
# usage: powershell -File tools\windows_commands.ps1 [-Folder C:\c]
#
# It is made for the Windows job of the CI. It needs WinLibs in C:\mingw64 and a folder that is not there yet, and it writes
# its small programs itself. A line that starts with PS is typed, its output stands below it. ok and FAILED are checks, INFO is
# a fact that nobody relies on yet. All of them stand together at the end, and the exit code is 1 when a check failed.
param([string] $Folder = 'C:\c')
$ErrorActionPreference = 'Stop'

$repository = Split-Path $PSScriptRoot
$build = 'gcc -std=c99 -pedantic-errors -Wall -Wextra -g -Werror=return-type'
$part = ''
$results = @()

# type one line, show its output and return it as text
function Invoke-Typed([string] $Line) {
    Write-Host "PS $(Get-Location)> $Line"
    $output = @(Invoke-Expression $Line | Out-String -Stream -Width 300 | ForEach-Object { $_.TrimEnd() })
    $output | ForEach-Object { Write-Host $_ }
    $output
}

# show a result and keep it for the list at the end
function Add-Result([string] $Kind, [string] $Text) {
    $result = '{0,-6} {1}: {2}' -f $Kind, $script:part, $Text
    Write-Host $result
    $script:results += $result
}

# a check of what a learner reads or hears
function Add-Check([string] $Text, $Works) {
    Add-Result $(if ($Works) { 'ok' } else { 'FAILED' }) $Text
}

# a fact that nobody relies on yet
function Add-Info([string] $Text, $Value) {
    Add-Result 'INFO' "${Text}: $Value"
}

# run the commands of one part in a new folder, an error ends the part and not the script
function Invoke-Part([string] $Name, [scriptblock] $Commands) {
    $script:part = $Name
    Write-Host "`n=== $Name"
    try {
        $place = "$Folder/$($Name -replace ' ', '_')"
        New-Item -ItemType Directory $place | Out-Null
        Set-Location $place
        & $Commands | Out-Null
    } catch {
        Add-Check "the part ended early: $_" $false
    }
}

Invoke-Part 'tools' {
    Add-Info 'PowerShell' $PSVersionTable.PSVersion
    foreach ($tool in 'gcc', 'gdb', 'cmake', 'ninja', 'mingw32-make') {
        Add-Info $tool (@(Invoke-Typed "$tool --version")[0])
    }
    Add-Check 'where.exe finds the gcc of C:\mingw64 first' (@(Invoke-Typed 'where.exe gcc')[0] -eq 'C:\mingw64\bin\gcc.exe')
}

Invoke-Part 'first program' {
    Set-Content main.c -Encoding ascii -Value @'
#include <stdio.h>

int main(void)
{
    printf("Hello, C!\n");
    return 0;
}
'@
    Invoke-Typed 'gcc -std=c99 main.c -o main'
    Add-Check 'the program is main.exe' (Test-Path main.exe)
    Add-Check './main starts it' ((Invoke-Typed './main') -contains 'Hello, C!')
    Invoke-Typed "$build main.c -o main"
    Add-Check 'the command with all flags works' ($LASTEXITCODE -eq 0)

    # a computer without the compiler
    $path = $env:Path
    $env:Path = "$env:SystemRoot\System32;$env:SystemRoot"
    try {
        Add-Check 'the program starts without the folder of the compiler in Path' ((Invoke-Typed './main') -contains 'Hello, C!')
    } finally {
        $env:Path = $path
    }

    # a missing semicolon
    (Get-Content main.c) -replace 'return 0;', 'return 0' | Set-Content main.c -Encoding ascii
    Invoke-Typed "$build main.c -o main"
    Add-Check 'an error stops the build' ($LASTEXITCODE -ne 0)
}

Invoke-Part 'numbers and addresses' {
    Set-Content main.c -Encoding ascii -Value @'
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    const int score = 7;
    const long long number = strtoll("99999999999", NULL, 10);
    printf("int %zu\n", sizeof(int));
    printf("long %zu\n", sizeof(long));
    printf("pointer %zu\n", sizeof(&score));
    printf("large %lld\n", 2500000000LL);
    printf("too large %d\n", number > INT_MAX);
    printf("address %p\n", (const void *) &score);
    return 0;
}
'@
    Invoke-Typed "$build main.c -o main"
    $output = Invoke-Typed './main'
    Add-Check '%zu prints a size' ($output -contains 'int 4')
    Add-Check '%lld prints a large number' ($output -contains 'large 2500000000')
    Add-Check 'strtoll finds a number that is too large for an int' ($output -contains 'too large 1')
    Add-Info 'size of a long, on Ubuntu 8' ($output -match '^long ')
    Add-Info 'size of a pointer, on Ubuntu 8' ($output -match '^pointer ')
    Add-Info 'form of an address, on Ubuntu 0x and 12 digits' ($output -match '^address ')
}

Invoke-Part 'input and exit status' {
    Set-Content main.c -Encoding ascii -Value @'
#include <stdio.h>

int main(void)
{
    int eggs = 0;
    printf("How many eggs? ");
    if (scanf("%d", &eggs) != 1) {
        fprintf(stderr, "That is not a number.\n");
        return 1;
    }
    printf("%d boxes\n", eggs / 6);
    return 0;
}
'@
    Invoke-Typed "$build main.c -o main"

    # the text comes through a pipe here, and PowerShell 5.1 must not put a byte order mark before it
    [Console]::InputEncoding = New-Object System.Text.UTF8Encoding $false
    Invoke-Typed "'abc' | ./main"
    Add-Check '$LASTEXITCODE is 1 after return 1' ((Invoke-Typed '$LASTEXITCODE') -contains '1')
    Add-Check 'a number is read' ((Invoke-Typed "'100' | ./main") -match '16 boxes')
    Add-Check '$LASTEXITCODE is 0 after a normal end' ((Invoke-Typed '$LASTEXITCODE') -contains '0')
}

Invoke-Part 'crash and debugger' {
    Set-Content main.c -Encoding ascii -Value @'
#include <stdio.h>

static void setScore(int *score)
{
    *score = 8;
}

int main(void)
{
    int rain[4] = {4, 0, 12, 3};
    char pet[] = "cat";
    printf("%s %d\n", pet, rain[2]);
    setScore(NULL);
    return 0;
}
'@
    Invoke-Typed "$build main.c -o main"
    Invoke-Typed './main'
    $status = $LASTEXITCODE
    Add-Check 'the exit status after a crash is not 0' ($status -ne 0)
    Add-Info 'exit status after a crash' $status

    # what a learner types in gdb stands in a file here
    Set-Content commands.txt -Encoding ascii -Value 'break main.c:12', 'run', 'print rain', 'print rain[2]', 'x/4xb pet',
        'continue', 'print score', 'backtrace', 'up'
    $output = Invoke-Typed 'gdb -q -batch -x commands.txt ./main'
    Add-Check 'gdb stops at a line and shows an array' ($output -match '\{4, 0, 12, 3\}')
    Add-Check 'gdb shows one box' ($output -match '^\$2 = 12$')
    Add-Check 'gdb shows the four bytes of a text' ($output -match '0x63\s+0x61\s+0x74\s+0x00')
    Add-Check 'gdb names the crash' ($output -match 'SIGSEGV')
    Add-Check 'gdb shows the empty pointer' ($output -match '^\$3 = .*0x0$')
    Add-Check 'backtrace shows who called' ($output -match '^#1 .*main')
}

Invoke-Part 'text files' {
    Set-Content main.c -Encoding ascii -Value @'
#include <stdio.h>

int main(void)
{
    FILE *file = fopen("rides.txt", "w");
    if (file == NULL) {
        return 1;
    }
    fprintf(file, "18\n");
    fclose(file);
    return 0;
}
'@
    Invoke-Typed "$build main.c -o main"
    Invoke-Typed './main'
    Add-Check 'cat shows the file' ((Invoke-Typed 'cat rides.txt') -contains '18')
    Add-Info 'bytes of the line 18 written with "w", on Ubuntu 3' (Get-Item rides.txt).Length
}

Invoke-Part 'several files' {
    New-Item -ItemType Directory common, clock | Out-Null
    Set-Content common/testing.h -Encoding ascii -Value @'
#ifndef TESTING_H
#define TESTING_H

#include <stdio.h>

#define CHECK_INT(expected, actual) checkInt((expected), (actual), __FILE__, __LINE__)

static int checkCount = 0;
static int failedCount = 0;

static void checkInt(int expected, int actual, const char file[], int line)
{
    ++checkCount;
    if (actual != expected) {
        ++failedCount;
        printf("%s:%d: failed: expected %d, got %d\n", file, line, expected, actual);
    }
}

static int testResult(void)
{
    printf("checks: %d, failed: %d\n", checkCount, failedCount);
    if (failedCount != 0) {
        return 1;
    }
    return 0;
}

#endif // TESTING_H
'@
    Set-Location clock
    Set-Content Minutes.h -Encoding ascii -Value @'
#ifndef CLOCK_MINUTES_H
#define CLOCK_MINUTES_H

int getMinutes(int hour, int minute);

#endif // CLOCK_MINUTES_H
'@
    Set-Content Minutes.c -Encoding ascii -Value @'
#include "Minutes.h"

int getMinutes(int hour, int minute)
{
    return hour * 60 + minute;
}
'@
    Set-Content main.c -Encoding ascii -Value @'
#include <stdio.h>

#include "Minutes.h"

int main(void)
{
    printf("%d minutes\n", getMinutes(1, 30));
    return 0;
}
'@
    Set-Content test_Minutes.c -Encoding ascii -Value @'
#include "Minutes.h"
#include "testing.h"

int main(void)
{
    CHECK_INT(90, getMinutes(1, 30));
    return testResult();
}
'@
    Set-Content CMakeLists.txt -Encoding ascii -Value @'
# C99 without extensions, and the warnings of the course
cmake_minimum_required(VERSION 3.16)
project(clock LANGUAGES C)
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
add_compile_options(-pedantic-errors -Wall -Wextra -g -Werror=return-type)

# program
add_executable(main main.c Minutes.c)

# tests
enable_testing()
add_executable(test_Minutes test_Minutes.c Minutes.c)
target_include_directories(test_Minutes PRIVATE ../common)
add_test(NAME test_Minutes COMMAND test_Minutes)
'@

    # by hand
    Invoke-Typed "$build -c main.c Minutes.c"
    Invoke-Typed 'gcc main.o Minutes.o -o main'
    Add-Check 'two object files become one program' ((Invoke-Typed './main') -contains '90 minutes')
    Invoke-Typed 'gcc main.o -o main'
    Add-Check 'a missing file stops the linker' ($LASTEXITCODE -ne 0)
    Invoke-Typed "$build -I../common test_Minutes.c Minutes.c -o test_Minutes"
    Add-Check './test_Minutes passes' ((Invoke-Typed './test_Minutes') -contains 'checks: 1, failed: 0')

    # with CMake
    Add-Check 'cmake takes Ninja without -G' ((Invoke-Typed 'cmake -S . -B build') -match 'Building for: Ninja')
    Invoke-Typed 'cmake --build build'
    Add-Check 'cmake --build works' ($LASTEXITCODE -eq 0)
    Add-Check './build/main starts the program' ((Invoke-Typed './build/main') -contains '90 minutes')

    # the line of Ubuntu is refused before anything of it runs
    $message = 'no error'
    try {
        Invoke-Typed 'cd build && ctest --output-on-failure'
    } catch {
        $message = "$_"
        Write-Host $message
    }
    Add-Check 'cd build and ctest are two lines, && is an error' ($message -match '&&')
    Invoke-Typed 'cd build'
    Add-Check 'ctest passes' ((Invoke-Typed 'ctest --output-on-failure') -match '^100% tests passed')

    # a mistake in the program
    (Get-Content ../Minutes.c) -replace 'hour \* 60 \+ minute', 'minute' | Set-Content ../Minutes.c -Encoding ascii
    Invoke-Typed 'cmake --build .'
    $output = Invoke-Typed 'ctest --output-on-failure'
    Add-Check 'ctest shows the line of a failed check' ($output -match 'test_Minutes\.c:6: failed: expected 90, got 30')
}

# the whole list once more, with the failed checks at the end
Set-Location $repository
$failed = @($results -match '^FAILED')
Write-Host "`n=== Checks"
$results -match '^ok' | ForEach-Object { Write-Host $_ }
$failed | ForEach-Object { Write-Host $_ }
Write-Host "`n=== Facts"
$results -match '^INFO' | ForEach-Object { Write-Host $_ }
Write-Host "`n$($failed.Count) of $(@($results -notmatch '^INFO').Count) checks failed"
exit [int] ($failed.Count -gt 0)
