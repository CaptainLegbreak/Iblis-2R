
## 2r-f14m (claude), 2026-12-16 14:22:16

# 0x000000014071FC60

Protobuf `CodedInputStream::ReadVarint32` / `ReadVarint64` wrapper reading a 32-bit unsigned varint from `CodedInput_14071CC20`.

## Blocker: LTCG interprocedural register allocation (volatile `r11` across external call)

The original image keeps `pInput` (`this`) in volatile register `r11` across the call to `0x140a6aff0` (`ReadVarint64FromArray`), and writes the returned buffer pointer back through `r11` after the call. Because `r11` is volatile in the Windows x64 ABI, a standalone `/c` translation unit must assume the external call clobbers `r11` and therefore allocates a second callee-saved register (`rdi` alongside `rbx`), adding prologue/epilogue saves and growing the function from 148 bytes to 153 bytes.

## What we tried
- Direct inline fallback (`ReadVarint64Fallback` returning `bool`): 156 bytes.
- Combined `ReadVarint64` inline helper: 176 bytes.
- Protobuf 3.x `VarintPair { uint64 first; bool second; }` returned by `ReadVarint64Fallback`: 153 bytes (exact control-flow shape; 5-byte excess is the extra callee-saved register save/restore).
