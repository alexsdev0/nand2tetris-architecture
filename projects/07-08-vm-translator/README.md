# Projects 07-08 - VM translator

C++17 translator from the Hack VM language to Hack assembly. Project 07 covers stack arithmetic and memory access; Project 08 adds program flow, functions, calls, returns, and bootstrap initialization.

## Build

```bash
g++ -std=c++17 -O2 -Wall -Wextra VMTranslator.cpp -o VMTranslator
```

## Run

Project 07 subset:

```bash
./VMTranslator --project7 testdata/07/StackArithmetic/SimpleAdd/SimpleAdd.vm
```

Full translator without bootstrap code:

```bash
./VMTranslator --no-bootstrap testdata/08/ProgramFlow/BasicLoop
```

Full translator with bootstrap code:

```bash
./VMTranslator testdata/08/FunctionCalls/FibonacciElement
```

The translator writes a `.asm` file next to the input file or directory. The supplied `.tst` files can be run with the nand2tetris CPU Emulator.
