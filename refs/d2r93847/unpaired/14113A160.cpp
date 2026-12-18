// D2R-only: resets the vtable, destroys the member at +50, then runs the base cleanup. Written from the disassembly.

struct Unk_14113A160
{
    const void* pVtable;   // +0x00
};

extern const void* const g_0000000141E6DCD0;   // 0x0000000141E6DCD0

void sub_00000001411004E0(void* pMember);   // 0x00000001411004E0
void sub_0000000141139DB0(void* pThis);   // 0x0000000141139DB0

// 0x000000014113A160
void sub_000000014113A160(Unk_14113A160* pThis)
{
    pThis->pVtable = &g_0000000141E6DCD0;
    sub_00000001411004E0(reinterpret_cast<char*>(pThis) + 0x50);
    sub_0000000141139DB0(pThis);
}
