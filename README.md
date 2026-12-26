# nand2tetris-architecture

HDL hardware, Hack assembly, and a C++17 assembler based on nand2tetris. Completed as a university project.

## Projects

| Project | Topics |
| --- | --- |
| 01 | Boolean logic: gates, multiplexers, demultiplexers |
| 02 | Boolean arithmetic: adders, incrementer, ALU |
| 03 | Sequential logic: registers, RAM, program counter |
| 04 | Hack machine language: `Mult.asm`, `Fill.asm` |
| 05 | Computer architecture: CPU, memory, computer |
| 06 | Hack assembler in C++17 |

## Technologies

- nand2tetris HDL and Hack assembly
- C++17
- Hardware Simulator and CPU Emulator

## Build and run

```bash
g++ -std=c++17 -O2 -Wall -Wextra projects/06-assembler/assembler.cpp -o assembler
./assembler projects/04-machine-language/Mult.asm
```

The assembler writes the `.hack` output next to the input file.

## HDL simulation

Open the `.hdl` files in the nand2tetris Hardware Simulator. Run the provided `.tst` scripts; expected results are in `.cmp` files.
