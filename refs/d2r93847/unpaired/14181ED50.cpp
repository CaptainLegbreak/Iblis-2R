// D2R-only: resets the vtable, destroys the member at +0x8, then runs the base cleanup. Written from the disassembly.

struct Unk_14181ED50
{
    const void* pVtable;   // +0x00
    char tMember[8];       // +0x08
};

extern const void* const g_000000014202A7E8;   // 0x000000014202A7E8

void sub_0000000141B09410(void* pMember);   // 0x0000000141B09410
void sub_0000000141B07F60(void* pThis);   // 0x0000000141B07F60

// 0x000000014181ED50
void sub_000000014181ED50(Unk_14181ED50* pThis)
{
    pThis->pVtable = &g_000000014202A7E8;
    sub_0000000141B09410(pThis->tMember);
    sub_0000000141B07F60(pThis);
}
