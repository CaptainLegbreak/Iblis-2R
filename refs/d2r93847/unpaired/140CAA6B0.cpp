// D2R-only (PopcornFX area): forwards its arguments and returns the first. Written from the disassembly.

struct Unk_140CAA6B0;

void* sub_0000000140CAC2C0(Unk_140CAA6B0* pThis, void* a2, void* a3, void* a4, int a5, void* a6);   // 0x0000000140CAC2C0

// 0x0000000140CAA6B0
Unk_140CAA6B0* sub_0000000140CAA6B0(Unk_140CAA6B0* pThis, void* a2, void* a3, void* a4, int a5, void* a6)
{
    sub_0000000140CAC2C0(pThis, a2, a3, a4, a5, a6);
    return pThis;
}
