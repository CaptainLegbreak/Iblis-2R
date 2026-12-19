
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:42:24

## 2r-l7c7, 2026-12-19
Length-delimited size of a full message: inline ByteSize (has_bits 0x10, cached size 0x14; bit 0: bool = 2 bytes,
computed branch-free as (bits & 1) * 2; bit 1: 1 + Int32Size of the int at 0x1C (negative = 10); unknown fields via
0x140A6CFB0 when the set at +8 is non-empty), then VarintSize32(size) + size. Same family as 0x1413DFCD0.
Likely LTCG-only: the original keeps the constant 1 in r11d across the call to 0x140A6CFB0 and uses it after the
call (`lea eax,[r11+r8]`), which only interprocedural register allocation allows; it also keeps 3 as an immediate
and tests bit 1 as `shr edx,1; test r11b,dl`. Our compile keeps 1/2/3 in callee-saved registers (5 pushes).
