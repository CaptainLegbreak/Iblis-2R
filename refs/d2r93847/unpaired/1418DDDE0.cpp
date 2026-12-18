// D2R-only: resets the vtable, destroys the member at +0x8, then runs the base cleanup. Written from the disassembly.

struct Unk_1418DDDE0
{
    const void* pVtable;   // +0x00
};

extern const void* const g_00000001420480D0;   // 0x00000001420480D0

void sub_0000000141B09410(void* pMember);   // 0x0000000141B09410
void sub_0000000141B07F60(void* pThis);   // 0x0000000141B07F60

// 0x00000001418DDDE0
void sub_00000001418DDDE0(Unk_1418DDDE0* pThis)
{
    pThis->pVtable = &g_00000001420480D0;
    sub_0000000141B09410(reinterpret_cast<char*>(pThis) + 0x8);
    sub_0000000141B07F60(pThis);
}
