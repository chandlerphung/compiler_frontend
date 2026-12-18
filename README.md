# Compiler Frontend

A self-directed C++ project to learn how compilers work. It currently has a hand-written lexer and a recursive-descent expression parser.

## Features
- **Lexer:** line and column tracking, keywords (`int`, `if`, `while`, ...), identifiers, integer literals, one- and two-character operators (`==`, `<=`, `!=`), and `//` comments
- **Parser:** builds an abstract syntax tree for arithmetic expressions with correct precedence (`*` `/` `%` before `+` `-`) and left associativity

## Status
The lexer is wired to `main` and prints tokens. The parser is implemented but not yet connected to `main`.

Planned next:
- Connect the parser to `main` and print the AST
- Parentheses and unary minus
- Float, char, and string literals
- Smart pointers in the AST

## Build and run
```
cmake -B build
cmake --build build
./build/[executable] examples/[file]
```

## Example
Input: `int x = 5;`

Output:
```
1:1  Int  'int'
1:5  Identifier  'x'
1:7  Assign  '='
1:9  IntegerLiteral  '5'
1:10  Semicolon  ';'
1:11  EndOfFile  ''
```

## Tech
C++, CMake