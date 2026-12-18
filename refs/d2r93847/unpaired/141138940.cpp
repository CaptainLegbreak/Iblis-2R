// D2R-only: resets the vtable, destroys the member at +8, then runs the base cleanup. Written from the disassembly.

struct Unk_141138940
{
    const void* pVtable;   // +0x00
    char tMember[8];       // +0x08
};

extern const void* const g_0000000141E6DB90;   // 0x0000000141E6DB90

void sub_00000001411004E0(void* pMember);   // 0x00000001411004E0
void sub_00000001410FFE20(Unk_141138940* pThis);   // 0x00000001410FFE20

// 0x0000000141138940
void sub_0000000141138940(Unk_141138940* pThis)
{
    pThis->pVtable = &g_0000000141E6DB90;
    sub_00000001411004E0(pThis->tMember);
    sub_00000001410FFE20(pThis);
}
