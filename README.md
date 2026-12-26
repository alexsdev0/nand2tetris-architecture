# nand2tetris - progetti 01-06

Raccolta dei progetti nand2tetris, organizzata per argomento. Questo lavoro è stato svolto nell’ambito di un progetto universitario. I sorgenti personali sono affiancati dai file di test necessari quando disponibili.

## Progetti

| Progetto | Argomento | Contenuto |
| --- | --- | --- |
| 01 | Logica booleana | Implementazioni HDL di porte logiche, mux e demux. |
| 02 | Aritmetica booleana | HalfAdder, FullAdder, Add16, Inc16 e ALU. |
| 03 | Logica sequenziale | Bit, registri, RAM e program counter. Le parti A e B sono raccolte nella stessa cartella. |
| 04 | Linguaggio macchina | `Mult.asm`, `Fill.asm` e relativi file di test. |
| 05 | Architettura del computer | Implementazioni HDL di CPU, Memory e Computer con test del progetto. |
| 06 | Assembler | Assembler Hack in C++17 con risoluzione di etichette e variabili. |

## Struttura

```text
projects/
  01-boolean-logic/
  02-boolean-arithmetic/
  03-sequential-logic/
  04-machine-language/
  05-computer-architecture/
  06-assembler/
```

## Strumenti

- Progetti HDL: **Hardware Simulator** incluso negli strumenti nand2tetris. Aprire il progetto e lanciare i test `.tst` disponibili.
- Progetti 04-05: **CPU Emulator** e **Hardware Simulator** inclusi negli strumenti nand2tetris.
- Progetto 06: compilatore C++17 (per esempio `g++`).

## Compilare e usare l'assembler (P06)

Da `projects/06-assembler/`:

```sh
g++ -std=c++17 -O2 -Wall -Wextra assembler.cpp -o assembler
./assembler ../04-machine-language/Mult.asm
```

L'assembler scrive `Mult.hack` accanto al file `.asm` di input.

## Note sui file

I file `.out`, le cartelle degli editor e i binari di compilazione non sono inclusi. I file `.cmp`, `.tst` e `.hack` in P05 sono mantenuti come fixture di test distribuite con i materiali del corso. 
