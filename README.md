# nand2tetris-architecture

HDL hardware, Hack assembly, a VM translator, a Jack compiler, and a Jack OS. Completed as a university project.

## Projects

| Project | Topics |
| --- | --- |
| 01 | Boolean logic |
| 02 | Boolean arithmetic and ALU |
| 03 | Sequential logic and memory |
| 04 | Hack machine language |
| 05 | CPU and computer architecture |
| 06 | Hack assembler (C++17) |
| 07-08 | VM-to-Hack translator (C++17) |
| 09 | Interactive Jack application |
| 10-11 | Jack syntax analyzer and compiler (C++17) |
| 12 | Jack operating system |

## Build

```bash
g++ -std=c++17 -O2 -Wall -Wextra projects/06-assembler/assembler.cpp -o assembler
g++ -std=c++17 -O2 -Wall -Wextra projects/07-08-vm-translator/VMTranslator.cpp -o VMTranslator
g++ -std=c++17 -O2 -Wall -Wextra projects/10-11-jack-compiler/JackCompiler.cpp -o JackCompiler
```

See each project README for usage and tests. HDL and VM programs use the nand2tetris simulators.
