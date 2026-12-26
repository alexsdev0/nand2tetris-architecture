# P06 - Assembler Hack

Assembler in C++17 per tradurre codice Hack `.asm` in parole binarie `.hack`. Supporta A-instructions numeriche e simboliche, C-instructions, label, simboli predefiniti e variabili allocate a partire da RAM[16].

## Compilazione

```sh
g++ -std=c++17 -O2 -Wall -Wextra assembler.cpp -o assembler
```

## Esecuzione

```sh
./assembler ../04-machine-language/Mult.asm
```

Il file `Mult.hack` viene generato accanto al sorgente assembly.
