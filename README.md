# nand2tetris-architecture

HDL hardware, Hack assembly, and a C++17 assembler.

University project based on nand2tetris and *The Elements of Computing Systems*.

## Projects

| Project | Topics |
| --- | --- |
| 01 | Boolean logic: gates, multiplexers, demultiplexers |
| 02 | Boolean arithmetic: adders, incrementer, ALU |
| 03 | Sequential logic: registers, RAM, program counter |
| 04 | Hack machine language: `Mult.asm`, `Fill.asm` |
| 05 | Computer architecture: CPU, memory, computer |
| 06 | Hack assembler in C++17 |

## Build and run the assembler

Requires a C++17 compiler.

```sh
g++ -std=c++17 -O2 -Wall -Wextra projects/06-assembler/assembler.cpp -o assembler
./assembler projects/04-machine-language/Mult.asm
```

The assembler writes `Mult.hack` next to the input file.

HDL projects can be opened and tested with the nand2tetris Hardware Simulator. Project 04 programs can be run with the CPU Emulator.
