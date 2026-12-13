struct sub_000000014005CBF0_Handle;
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0

struct Owner_1401C8C90
{
    const void* pVtbl;
};
void sub_00000001401C8B20(Owner_1401C8C90* pThis);   // 0x00000001401C8B20
extern const char g_000000014171FBE8[];   // 0x000000014171FBE8

// 0x00000001401C8C90
void sub_00000001401C8C90(Owner_1401C8C90* pThis)
{
    pThis->pVtbl = g_000000014171FBE8;
    char* pEntry = reinterpret_cast<char*>(pThis) + 0xC88;
    for (long long i = 9; i != 0; --i)
    {
        pEntry -= 0x28;
        sub_000000014005CBF0(reinterpret_cast<sub_000000014005CBF0_Handle*>(pEntry));
    }
    sub_00000001401C8B20(pThis);
}
