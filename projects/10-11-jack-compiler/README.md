# Projects 10-11 - Jack compiler

C++17 Jack tokenizer, recursive-descent syntax analyzer, and VM code generator.

## Build

```bash
g++ -std=c++17 -O2 -Wall -Wextra JackCompiler.cpp -o JackCompiler
```

## Syntax analysis (Project 10)

```bash
./JackCompiler --xml testdata/10/Square
```

For each `.jack` source, this writes a token stream (`*T.xml`) and a parse tree (`*.xml`).

## VM code generation (Project 11)

```bash
./JackCompiler --vm testdata/11/Square
```

This writes one `.vm` file for each Jack source. The generated VM code runs in the nand2tetris VM Emulator.

`expected/10` contains the official XML comparison files. One tokenizer fixture was corrected to match the supplied `SquareGame.jack` source (`113`, lowercase `q`).
