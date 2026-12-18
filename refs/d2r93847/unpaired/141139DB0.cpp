// D2R-only: resets the vtable, destroys the member at +8, then runs the base cleanup. Written from the disassembly.

struct Unk_141139DB0
{
    const void* pVtable;   // +0x00
};

extern const void* const g_0000000141E6DC90;   // 0x0000000141E6DC90

void sub_00000001411004E0(void* pMember);   // 0x00000001411004E0
void sub_0000000141138930(void* pThis);   // 0x0000000141138930

// 0x0000000141139DB0
void sub_0000000141139DB0(Unk_141139DB0* pThis)
{
    pThis->pVtable = &g_0000000141E6DC90;
    sub_00000001411004E0(reinterpret_cast<char*>(pThis) + 0x8);
    sub_0000000141138930(pThis);
}
