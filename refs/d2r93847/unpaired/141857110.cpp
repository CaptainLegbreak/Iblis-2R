// 0x0000000141857110
// D2R-only: resets the vtable, runs the object's own cleanup (0x1418604E0), destroys the member at +0x8, then runs the
// base cleanup. Written from the disassembly, in the shape of the verified 0x14181ED50.

struct Unk_141857110
{
    const void* pVtable;   // +0x00
    char tMember[8];       // +0x08
};

extern const void* const g_0000000142031FC0;   // 0x0000000142031FC0

void sub_00000001418604E0(Unk_141857110* pThis);   // 0x00000001418604E0
void sub_0000000141B09410(void* pMember);   // 0x0000000141B09410
void sub_0000000141B07F60(void* pThis);   // 0x0000000141B07F60

// 0x0000000141857110
void sub_0000000141857110(Unk_141857110* pThis)
{
    pThis->pVtable = &g_0000000142031FC0;
    sub_00000001418604E0(pThis);
    sub_0000000141B09410(pThis->tMember);
    sub_0000000141B07F60(pThis);
}
