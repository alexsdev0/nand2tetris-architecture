
//      This,       file,   is,                     part, of, www.nand2tetris.org
//      and,        the,    book,                   "The, Elements, of, Computing, Systems"
//      by,         Nisan,  and,                    Schocken, MIT Press.
//      File,       name:,  projects/04/Fill.asm

//      Runs,       an,     infinite,               loop, that, listens, to, the, keyboard, input.
//      When,       a,      key,                    is, pressed, (any, key), the program blackens the screen
//      i.e.,       writes, "black",                in, every, pixel., When, no, key, is, pressed, the
//      program,    clears, the,                    screen, i.e. writes "white" in every pixel.

//      Put,        your,   code,                   here.

(LOOP)

@KBD
D=M
@BLACK
D                                                                                                               ;JGT

@WHITE
0                                                                                                               ;JMP

(BLACK)

@SCREEN
D=A
@addr
M=D

@8192
D=A
@n
M=D

(BLACK_LOOP)

@n
D=M
@BLACK_END
D                                                                                                               ;JEQ

@addr
A=M
M=-1

@addr
M=M+1

@n
M=M-1

@BLACK_LOOP
0                                                                                                               ;JMP

(BLACK_END)

@LOOP
0                                                                                                               ;JMP

(WHITE)

@SCREEN
D=A
@addr
M=D

@8192
D=A
@n
M=D

(WHITE_LOOP)

@n
D=M
@WHITE_END
D                                                                                                               ;JEQ

@addr
A=M
M=0

@addr
M=M+1

@n
M=M-1

@WHITE_LOOP
0                                                                                                               ;JMP

(WHITE_END)

@LOOP
0                                                                                                               ;JMP
