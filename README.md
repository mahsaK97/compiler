# Compiler

A compiler project implemented in **C++17**, featuring a lexical analyzer (Lexer), a parser, token definitions, and automated tests using GoogleTest.

The project is being developed with a modular architecture using CMake, with the goal of implementing the fundamental stages of compiler construction.

## Features

### 1. Lexical Analysis (Lexer)
- Tokenization of source code.
- Recognition of keywords, identifiers, and literals.
- Support for integer and decimal numbers.
- Support for string literals.
- Recognition of arithmetic, comparison, and logical operators.
- Handling of punctuation and delimiters.
- Single-line comment handling (`//`).
- Line number tracking.
- Error handling for unexpected characters and unterminated strings.
- End-of-file token generation.

### 2. Syntax Analysis (Parser)

The parser is under development and includes:

- Recursive descent parsing.
- Expression parsing with operator precedence.
- Unary and binary expressions.
- Variable and assignment expressions.
- Function calls and arguments.
- Array literals and array indexing.
- Abstract Syntax Tree (AST) structures.
- Statement parsing, including conditional and loop constructs.

### 3. Testing
- Automated unit tests using GoogleTest.
- Lexer tests covering token types, keywords, operators, literals, comments, and error handling.
- CMake integration for building and discovering tests.
- GoogleTest dependency management through CMake FetchContent.

## Project Structure

```text
compiler/
│
├── Include/
│   ├── Lexer.h
│   ├── Parser.h
│   └── Token.h
│
├── Src/
│   ├── Lexer.cpp
│   ├── Parser.cpp
│   ├── Token.cpp
│   └── main.cpp
│
├── Tests/
│   ├── CMakeLists.txt
│   └── test_lexer.cpp
│
├── Docs/
│   └── Grammar.md
│
├── CMakeLists.txt
└── .gitignore
```

## Technologies

- **Language:** C++17
- **Build System:** CMake (3.16 or later)
- **Testing Framework:** GoogleTest 1.14.0
- **Version Control:** Git & GitHub

## Build Instructions

### Prerequisites

Make sure the following tools are installed:

- A C++ compiler supporting C++17.
- CMake 3.16 or later.
- Git.
- Internet connection for downloading GoogleTest if it is not already installed.

### 1. Clone the Repository

```bash
git clone https://github.com/mahsaK97/compiler.git
cd compiler
```

### 2. Configure the Project

```bash
cmake -S . -B build
```

### 3. Build

```bash
cmake --build build
```

### 4. Run the Compiler

On Windows:

```powershell
.\build\compiler.exe
```

The current executable runs a predefined source-code example through the Lexer and prints the resulting token lexemes.

### 5. Run Tests

```bash
ctest --test-dir build --output-on-failure
```

## Language Grammar

The language grammar and supported syntax rules are documented in:

[`Docs/Grammar.md`](Docs/Grammar.md)

## Project Status

This project is actively under development.

The current focus is on building and testing the core compiler components, improving lexical analysis, and expanding parser functionality.

Future development will focus on completing syntax analysis and extending the compiler pipeline.

## License

This project is currently provided for educational and development purposes.