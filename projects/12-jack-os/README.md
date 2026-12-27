# Project 12 - Jack OS

Jack OS modules for memory allocation, arrays, arithmetic, strings, screen graphics, text output, keyboard input, and system startup.

Compile all modules and a test program together with the nand2tetris Jack compiler, then run the generated VM code in the VM Emulator. Unit test fixtures are in `testdata/`.

Seven modules are adapted from an Apache-2.0-licensed implementation; see `NOTICE.md` and `LICENSE-APACHE-2.0.txt`. `Memory.jack` contains a first-fit heap allocator with sorted free-list insertion and adjacent-block coalescing.
