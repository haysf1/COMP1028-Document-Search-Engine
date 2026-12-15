# Build and Run Instructions

## Requirements
- Windows
- GCC compiler (MinGW-w64 / MSYS2)
- GNU Make (optional, required for running the test suite)

## Build from source
Open a terminal in the submission_package directory and run:

    gcc -std=c99 -Wall -Wextra -Iinclude src/main.c src/loader.c src/tokenizer.c src/inverted_index.c src/query_ranker.c src/ui_report.c -o search_engine.exe

## Run
From the submission_package directory, run:

    .\search_engine.exe

Note: Some Windows devices may block unsigned executables due to application-control or code-integrity policies.

## Tests
The Makefile provides eight unit-test targets. With GNU Make installed, run:

    make test

Run this command from the submission_package directory.

## Included files
- include/: application header files
- src/: application C source files
- tests/: unit-test source files, benchmark source and test fixtures
- Makefile: build and test configuration
- README.md: project overview and documentation
- search_engine.exe: prebuilt Windows executable
