# 140B3BCF0

## Round 32 slot selection

- Ranked list rank 31, table 0x1417780B0 section .rdata family Game/unknown.
- Slot index 1 VA 0x140B3BCF0 size 379.
- Nearest matched slot 3 VA 0x140B3BB00 size 300 gap 20.84%.
- Matched slots in table 0x1417780B0: slot 3 140B3BB00 (`sub_0000000140B3BB00`, TACT field parser) and slot 4 140B3B330. The table is the TACT config validation cluster.

## Round 32 pre-build facts

- Target reads parser +0x18 (row pointer array; stride 0x18) and +0x20 (row count). For each row it reads the C string at row+0, matches it against the 0xF TACT field descriptors at g_1411780E0 (stride 0x48) with an inline byte strcmp, stores the field index at row+0x10 and marks a local present[15] byte.
- After rows it loops the 15 descriptors; a missing optional field has descriptor flags (+0x38) bit 1. A missing required field logs via sub_140BD1C10("tact", 4, "<>", 0, "Required column is missing: %s", descriptor->szName) and returns false; otherwise returns true.
- Style copied from queue/matched/140B3BB00/candidate.cpp (same TACT field descriptor struct, strides, logging call and literals).

## Round 32 result

- Guessed name: `sub_0000000140B3BCF0` (TACT config required-field check; same table/stride/descriptor style as `sub_0000000140B3BB00`).
- Target: 379 bytes, 100 instructions. Best: DIFF, 362/379 bytes, 99/100 instructions (1 real attempt logged; scratch calls recorded nothing).
- The instruction sequence matches the target except register allocation: target keeps the descriptor base in `rbx` and zero in `r11d`, and row first char in `ebp`/rest pointer in `rsi`; this build swaps them (`r11`/`rbx`, `esi`/`rbp`). That changes REX prefixes and loop-alignment padding and leaves one fewer `nop` instruction.
- Source audit/claim/submission: none (no EQUAL).
