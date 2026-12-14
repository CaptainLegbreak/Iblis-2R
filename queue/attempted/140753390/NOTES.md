
## 2r-8hy5 (claude), 2026-12-14 18:54:17

# 0x140753390
Protobuf message factory: GetAllocator()->Allocate(0x30, 0x10), vtable 0x141751010, metadata 0, sub_140713320(), has-bits + cached size zeroed as one qword at +0x10, +0x18 = empty string g_141DEAF58, +0x20 = 0, +0x28 short 0, +0x2A bool 0 (template 141226FC0). The original writes every zero as an imm32 store (mov qword ptr [rbx+8], 0 etc.) and merges +0x10/+0x14 into one qword store; our compile keeps a zero register across the call (154 vs 144). imm32 zero stores family.
