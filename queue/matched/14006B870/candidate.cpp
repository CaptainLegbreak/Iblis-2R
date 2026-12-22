extern char g_0000000141749DB0[];   // 0x0000000141749DB0

struct Message_000000014071C5F0
{
    void MergeFrom(const Message_000000014071C5F0& from);   // 0x000000014071C5F0
    const void* pVtbl;                      // 0x00
    unsigned long long a[16];               // 0x08
    int n88;                                // 0x88
};


// Copy-constructs the table: an empty body, then the contents copied by the helper, then the trailing int.
// 0x000000014006B870
Message_000000014071C5F0* sub_000000014006B870(Message_000000014071C5F0* pTo, const Message_000000014071C5F0* pFrom)
{
    pTo->pVtbl = g_0000000141749DB0;
    for (int i = 0; i < 16; ++i)
        pTo->a[i] = 0;
    pTo->MergeFrom(*(const Message_000000014071C5F0*)pFrom);
    pTo->n88 = pFrom->n88;
    return pTo;
}
