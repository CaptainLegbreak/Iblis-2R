void sub_0000000140064A00(void* pEntry);   // 0x0000000140064A00

struct sub_000000014051E4F0_Part
{
    char aData[0x38];
    ~sub_000000014051E4F0_Part() { sub_0000000140064A00(this); }
};

struct sub_000000014051E4F0_Entry
{
    char aUnk00[0x08];                     // 0x00
    sub_000000014051E4F0_Part aParts[3];   // 0x08
};

// Destroys every entry of the range [pFirst, pLast).
// 0x000000014051E4F0
void sub_000000014051E4F0(sub_000000014051E4F0_Entry* pFirst, sub_000000014051E4F0_Entry* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~sub_000000014051E4F0_Entry();
}
