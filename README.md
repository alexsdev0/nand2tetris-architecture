# nand2tetris-architecture

Implementazioni HDL, programmi Hack e un assembler in C++17 basati sul percorso nand2tetris. Il repository raccoglie i progetti svolti nell’ambito di un progetto universitario.

## Obiettivi

- Implementare porte logiche e componenti combinatori in HDL
- Costruire componenti aritmetici e circuiti sequenziali
- Realizzare memoria, CPU e computer Hack
- Scrivere programmi in linguaggio macchina Hack
- Tradurre programmi Hack assembly in codice binario con un assembler C++17

## Progetti

| Progetto | Argomento | Componenti principali |
| --- | --- | --- |
| 01 | Logica booleana | Porte logiche, mux e demux |
| 02 | Aritmetica booleana | HalfAdder, FullAdder, Add16, Inc16, ALU |
| 03 | Logica sequenziale | Bit, registri, RAM e program counter |
| 04 | Linguaggio macchina | `Mult.asm`, `Fill.asm` e file di test |
| 05 | Architettura del computer | CPU, memoria e computer Hack |
| 06 | Assembler | Assembler Hack in C++17 |

## Tecnologie

- HDL nand2tetris
- Hack assembly e codice macchina
- C++17
- Hardware Simulator e CPU Emulator di nand2tetris

## Struttura

```text
projects/
  01-boolean-logic/             Porte e componenti combinatori
  02-boolean-arithmetic/        Aritmetica e ALU
  03-sequential-logic/          Registri, RAM e PC
  04-machine-language/          Programmi Hack e test
  05-computer-architecture/     CPU, Memory, Computer e test
  06-assembler/                 Sorgente C++ dell'assembler
```

## Assemblatore Hack

L’assembler usa due passaggi. Nel primo associa le etichette agli indirizzi ROM; nel secondo traduce le istruzioni e assegna indirizzi RAM alle variabili. Supporta simboli predefiniti, A-instructions, C-instructions, destinazioni e salti.

### Compilazione

Da questa cartella:

```bash
g++ -std=c++17 -O2 -Wall -Wextra projects/06-assembler/assembler.cpp -o assembler
```

### Avvio

```bash
./assembler projects/04-machine-language/Mult.asm
```

Il file `.hack` viene generato accanto al file assembly di input. Per eseguire il programma, carica il file generato nel CPU Emulator.

## Simulazione HDL

Apri i componenti `.hdl` nel Hardware Simulator di nand2tetris. Per i progetti che includono file `.tst`, carica il test corrispondente e avvialo dal simulatore. I file `.cmp` definiscono i risultati attesi.

## Stato del progetto

Sono inclusi i progetti 01–06. Il progetto 06 contiene l’implementazione dell’assembler Hack in C++17.
