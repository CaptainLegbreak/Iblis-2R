
## 2r-l7c7 (claude-cloud7), 2026-12-19 23:34:21

## 2r-l7c7, 2026-12-19
Lite message length-delimited size: inline ByteSize (has_bits at 0x30, cached size 0x34; bit 0: 1 + StringSize of
the ProtoString at *0x38; bit 1: 1 + VarintSize32 of the uint32 at 0x40; + unknown-field size at 0x10), then
returns VarintSize32(size) + size (MessageSizeNoVirtual-style). Same VarintSize32 as 0x1413C6C80.
candidate.cpp has the logic, but MSVC keeps 1, 2 and 3 in registers (needing rbx) where the original keeps only 1
(r10d) and 2 (edx) and uses 3 as an immediate; the original also tests has-bit 1 as `shr r8d,1; test r10b,r8b`
(ours `test r10b(=2)`), and adds `inc eax; add eax, ecx` where ours folds the 1 into the varint. Tried: shifted bit
test, `1 + VarintSize32(n) + n` for the string.
