# IFJ25 Compiler

Team project for the courses **IFJ** and **IAL** at FIT VUT.  
The goal of the project was to implement a compiler for the imperative language **IFJ25**, a simplified subset of Wren. The compiler reads IFJ25 source code from standard input and translates it into the target intermediate language **IFJcode25**.

The implementation is written in **C** and was developed as a team project.

## Project overview

The compiler performs the main phases of compilation:

- lexical analysis,
- syntax analysis,
- semantic analysis,
- symbol table management,
- generation of IFJcode25.

The compiler is used as a command-line filter:

```bash
./compiler < input.ifj25 > output.ifjcode25
```

Generated IFJcode25 can then be executed by the provided IFJcode25 interpreter.

## My contribution

This was a **team project**. My main responsibility was:

- implementation of the **lexical analyzer**,
- implementation of scanner tests,
- implementation of the **symbol table**.

The lexical analyzer is responsible for reading the source program and converting the input stream into tokens used by the parser. It handles identifiers, keywords, literals, operators, comments, whitespace and lexical errors.

The symbol table is used to store and look up identifiers and their metadata during compilation. In this project, the symbol table was implemented using a **height-balanced binary search tree**, according to the assigned project variant.

## Lexical analyzer

The scanner is based on a deterministic finite state machine. It reads characters from the input and groups them into lexical units.

It recognizes, among other things:

- identifiers,
- keywords,
- integer and floating-point literals,
- string literals,
- multiline string literals,
- operators and punctuation,
- line comments,
- nested block comments.

The scanner exposes a token-reading interface used by the parser. When it detects an invalid lexical sequence, it reports a lexical error.

## Symbol table

The symbol table stores information about identifiers used in the program. It is used mainly during semantic analysis and code generation.

The implementation supports standard operations such as:

- insertion,
- lookup,
- deletion,
- scope-related identifier management.

For this project variant, the symbol table was implemented using a **height-balanced binary search tree**. This keeps lookup and insertion efficient even as the number of stored identifiers grows.

## Implemented compiler parts

The project as a whole contains these main modules:

- scanner / lexical analyzer,
- parser using recursive descent and precedence analysis,
- semantic analyzer,
- symbol table,
- IFJcode25 generator,
- support utilities and error handling.

## Language

The source language is **IFJ25**. It supports:

- variables,
- functions,
- static getters and setters,
- expressions,
- conditions,
- loops,
- built-in functions from the `Ifj` namespace,
- basic dynamic typing.

The target language is **IFJcode25**, an intermediate instruction-based language used for interpretation of the translated program.

## Build

The project is built using `make`:

```bash
make
```

To remove generated build files:

```bash
make clean
```

## Usage

Example usage:

```bash
./compiler < program.ifj25 > program.ifjcode25
```

If the translation succeeds, the compiler returns exit code `0`.  
Compilation errors are reported using the required project error codes and diagnostic messages are printed to standard error.

## Testing

The project was tested using custom tests for individual modules and integration tests for the complete compiler pipeline.

The lexical analyzer was also tested separately, without requiring the full parser or semantic analyzer. This made it easier to verify token recognition, edge cases and lexical error handling independently.

## Technologies

- C
- Makefile
- IFJ25
- IFJcode25
- Git / GitHub

## Team

This project was developed by a four-member team.

Documented task distribution:

- **David Macek** — lexical analysis, symbol table implementation
- Jan Schoř — syntax analysis, documentation
- Adam Koláček — semantic analysis
- Tomáš Žluč — code generation

## Notes

This repository is a school project from FIT VUT. It demonstrates implementation of a compiler pipeline in C, including scanner design, parsing, semantic checks, symbol table implementation and target code generation.
