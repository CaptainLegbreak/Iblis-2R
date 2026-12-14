extern char g_0000000141749DB0[];   // 0x0000000141749DB0

struct Table_14006B870
{
    const void* pVtbl;                      // 0x00
    unsigned long long a[16];               // 0x08
    int n88;                                // 0x88
};

void sub_000000014071C5F0(Table_14006B870* pTo, const Table_14006B870* pFrom);   // 0x000000014071C5F0

// Copy-constructs the table: an empty body, then the contents copied by the helper, then the trailing int.
// 0x000000014006B870
Table_14006B870* sub_000000014006B870(Table_14006B870* pTo, const Table_14006B870* pFrom)
{
    pTo->pVtbl = g_0000000141749DB0;
    for (int i = 0; i < 16; ++i)
        pTo->a[i] = 0;
    sub_000000014071C5F0(pTo, pFrom);
    pTo->n88 = pFrom->n88;
    return pTo;
}
