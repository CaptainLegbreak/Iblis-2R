extern char g_000000014165D1D0[];   // 0x000000014165D1D0

struct Message_00000001406AC8F0
{
    void MergeFrom(const Message_00000001406AC8F0& from);   // 0x00000001406AC8F0
    const void* pVtbl;                      // 0x00
    unsigned long long a[16];               // 0x08
    int n88;                                // 0x88
};


// Copy-constructs the table: an empty body, then the contents copied by the helper, then the trailing int.
// 0x0000000140066050
Message_00000001406AC8F0* sub_0000000140066050(Message_00000001406AC8F0* pTo, const Message_00000001406AC8F0* pFrom)
{
    pTo->pVtbl = g_000000014165D1D0;
    for (int i = 0; i < 16; ++i)
        pTo->a[i] = 0;
    pTo->MergeFrom(*(const Message_00000001406AC8F0*)pFrom);
    pTo->n88 = pFrom->n88;
    return pTo;
}
