// 0x00000001418912E0
// D2R-only: resets the vtable, runs the object's own cleanup (0x141895650), destroys the member at +0x8, then runs the
// base cleanup. Written from the disassembly, in the shape of the verified 0x14181ED50.

struct Unk_1418912E0
{
    const void* pVtable;   // +0x00
    char tMember[8];       // +0x08
};

extern const void* const g_000000014203D460;   // 0x000000014203D460

void sub_0000000141895650(Unk_1418912E0* pThis);   // 0x0000000141895650
void sub_0000000141B09410(void* pMember);   // 0x0000000141B09410
void sub_0000000141B07F60(void* pThis);   // 0x0000000141B07F60

// 0x00000001418912E0
void sub_00000001418912E0(Unk_1418912E0* pThis)
{
    pThis->pVtable = &g_000000014203D460;
    sub_0000000141895650(pThis);
    sub_0000000141B09410(pThis->tMember);
    sub_0000000141B07F60(pThis);
}
