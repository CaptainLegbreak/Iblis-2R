struct sub_000000014005CC00_Handle;
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00

struct Owner_140186870
{
    const void* pVtbl;
};
void sub_0000000140186700(Owner_140186870* pThis);   // 0x0000000140186700
extern const char g_0000000141633970[];   // 0x0000000141633970

// 0x0000000140186870
void sub_0000000140186870(Owner_140186870* pThis)
{
    pThis->pVtbl = g_0000000141633970;
    char* pEntry = reinterpret_cast<char*>(pThis) + 0xC88;
    for (long long i = 9; i != 0; --i)
    {
        pEntry -= 0x28;
        sub_000000014005CC00(reinterpret_cast<sub_000000014005CC00_Handle*>(pEntry));
    }
    sub_0000000140186700(pThis);
}
