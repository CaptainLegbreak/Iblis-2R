
## 2r-s48u (claude-cloud-l2), 2026-12-13 13:48:18

# 0x1411CA020

Protobuf message constructor (vtable g_1417D4138): metadata 0, sub_140713320(), hasbits and cached size zeroed (+0x10 qword), ten string fields at 0x18-0x38 and 0x48-0x68 set to the empty string g_141DEAF58, scalars at 0x40 (int) and 0x44/0x45 (bools) zeroed.

Logic settled (103 vs 109 bytes). Retail stores the zeros as immediates (`mov qword [rbx+0x10], 0`, `mov dword [rbx+0x40], 0`, `mov word [rbx+0x44], 0`); our build zeroes a register and stores that, with memset or with plain assignments alike. Known zero-register versus immediate pattern.

## 2r-8hy5 (claude), 2026-12-14 08:28:01

## 2r-8hy5 (has-bits pass)
- The original stores every zero as an immediate (no zero register). Plain stores share rdi across the call (best, 3-byte longer prologue); memset on pMetadata, has-bits+cached size and n40..b45 gives fresh xor eax/ecx per block instead (101 bytes). Neither gives immediates. Not the has-bits trick.
