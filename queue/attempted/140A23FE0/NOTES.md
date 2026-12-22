
## 2r-8hy5 (claude), 2026-12-22 04:45:22Z

# 0x140A23FE0 (chat 2r-8hy5)

Map (candidate.cpp): pm_dx12 factory Create(pValue, ppOut) returning ErrorInfo through the hidden pointer. Allocates
0x3A0 from this->+0x10, constructs (0x140A38210), sets vtables g_141766248 (+0) and g_141767AE8 (+0x20), +0x398 = 0
then *pValue, Init (0x140A330F0) into a temp. Error: copy the error out first, then destroy (0x140A312B0) and Free
through this->+0x10. Success: 0x30-byte tracker from device(+0x28)->+0x390 allocator {-1, 0, 0, 0, list
device+0x478, allocator}, stored at +0x58; *ppOut = object; result 0.

With one NRVO result variable the code matches except the frame: the original pushes rbp/rsi/rdi/r14/r15 and saves
only rbx in a home slot (267 vs 254 B: ours saves rbx/rbp/rsi in home slots and pushes three). Not found what makes
MSVC prefer pushes here.
