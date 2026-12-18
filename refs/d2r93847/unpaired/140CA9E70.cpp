// D2R-only (PopcornFX area): forwards its arguments and returns the first. Written from the disassembly.

struct Unk_140CA9E70;

void* sub_0000000140CAC040(Unk_140CA9E70* pThis, void* a2, void* a3, void* a4, int a5, void* a6);   // 0x0000000140CAC040

// 0x0000000140CA9E70
Unk_140CA9E70* sub_0000000140CA9E70(Unk_140CA9E70* pThis, void* a2, void* a3, void* a4, int a5, void* a6)
{
    sub_0000000140CAC040(pThis, a2, a3, a4, a5, a6);
    return pThis;
}
