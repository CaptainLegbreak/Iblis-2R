// D2R-only: resets the vtable, destroys the member at +0x8, then runs the base cleanup. Written from the disassembly.

struct Unk_141891200
{
    const void* pVtable;   // +0x00
};

extern const void* const g_000000014203D888;   // 0x000000014203D888

void sub_0000000141B09410(void* pMember);   // 0x0000000141B09410
void sub_0000000141B07F60(void* pThis);   // 0x0000000141B07F60

// 0x0000000141891200
void sub_0000000141891200(Unk_141891200* pThis)
{
    pThis->pVtable = &g_000000014203D888;
    sub_0000000141B09410(reinterpret_cast<char*>(pThis) + 0x8);
    sub_0000000141B07F60(pThis);
}
