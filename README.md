# ARMv4T CPU Emulator

A from-scratch emulator of the ARMv4T (ARM7TDMI) instruction set, written in C99. It implements the classic fetch / decode / execute loop, ARM condition codes and little-endian memory — no emulation libraries.

> Work in progress: this is the foundation of a Game Boy Advance emulator (the GBA runs an ARM7TDMI).

## Why ARMv4T?

The ARMv4T architecture, implemented by the ARM7TDMI, is the CPU of the Game Boy Advance. Building it from scratch is a hands-on way to learn instruction encoding, condition flags, CPU modes and memory models — and it is the base for a GBA emulator.

## Features

Implemented:

- Fetch / decode / execute loop for 32-bit ARM instructions
- Conditional execution: all 15 ARM condition codes (EQ, NE, CS, CC, MI, PL, VS, VC, HI, LS, GE, LT, GT, LE, AL)
- Data processing: MOV, ADD, SUB, AND, CMP with immediate (including rotated) and register operands (the S bit updates the N and Z flags)
- Branches: B, BL with ARM's +8 pipeline offset
- Load/store: LDR, STR (word, immediate offset, U bit)
- Flat 64 KiB little-endian memory with a binary loader
- Register dump (R0-R15 + CPSR) for debugging

Not yet implemented (roadmap):

- Thumb (16-bit) instruction set
- Shifted register operands
- C and V flag computation
- Remaining data-processing opcodes (EOR, ORR, BIC, MVN, TST, TEQ, ADC, SBC, RSB, RSC, CMN)
- Byte/halfword accesses, pre/post-indexing, writeback, register offsets
- CPU modes and exceptions (IRQ, FIQ, SVC, ABT, UND), banked registers, SPSR
- Cycle-accurate timing
- Memory-mapped I/O (GBA: PPU, timers, DMA, interrupts)

## Build

```sh
make
```

Requires a C99 compiler (`cc`, `gcc` or `clang`). No external dependencies.

## Run

```sh
./armv4t-emulator [binary] [steps]
```

Run from the repository root. With no arguments the emulator loads `test/test.bin` and executes 100 instructions, then dumps the register file. Both arguments are optional: they override the binary path and the number of instructions to execute.

## Test program

`test/test.s` exercises data processing, memory access and a branch:

```asm
    MOV R0, #42
    MOV R1, #0x100
    STR R0, [R1]
    MOV R0, #0
    LDR R0, [R1]
    B .
```

Disassembly produced by `arm-none-eabi-objdump`:

```text
00000000 <_start>:
   0: e3a0002a   mov r0, #42
   4: e3a01c01   mov r1, #0x100
   8: e5810000   str r0, [r1]
   c: e3a00000   mov r0, #0
  10: e5910000   ldr r0, [r1]
  14: eafffffe   b   14 <_start+0x14>
```

Build and run it with:

```sh
make test
```

This assembles `test/test.s`, converts it to a raw binary and runs the emulator on it. Expected result: `R0 = 0x0000002A`, `R1 = 0x00000100` and `R15 = 0x00000014` (the `B .` loop).

Requires the GNU Arm Embedded toolchain (`arm-none-eabi-as`, `arm-none-eabi-objcopy`).

## Project structure

```text
include/cpu.h      CPU state (registers, CPSR, SPSR fields) and decode API
include/memory.h   Memory interface
src/cpu.c          Fetch, decode, condition evaluation, instruction execution
src/main.c         Entry point: load a binary, run N steps, dump registers
src/memory.c       Little-endian memory access and binary loader
test/test.s        ARM assembly test program
```

## Design notes

- Decoding extracts fields from the 32-bit instruction word: bits 27-26 select the instruction class, bits 24-21 the data-processing opcode.
- Condition codes are evaluated before execution; a failing condition skips the instruction.
- The S bit (bit 20) controls whether a data-processing instruction updates the CPSR flags (N and Z for now).
- Immediate operands are decoded with the 4-bit rotate field: value = imm8 ROR (2 * rotate).
- Branch targets follow ARM's pipeline semantics: instruction address + 8 + offset.
- Memory is a flat 64 KiB array with explicit little-endian 8/16/32-bit accessors.

## Next steps

- Add the Thumb instruction set (required by the GBA).
- Implement shifted register operands, C/V flags, more data-processing instructions and byte accesses.
- Move on to the GBA: memory map, PPU, timers, DMA and interrupts.

## Author

Elyes Rahal — 42 Nice — [GitHub](https://github.com/Elyesthe1)
