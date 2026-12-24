void sub_000000014005FB00(void* pEntry);   // 0x000000014005FB00

struct sub_00000001404B01C0_Part
{
    char aData[0x38];
    ~sub_00000001404B01C0_Part() { sub_000000014005FB00(this); }
};

struct sub_00000001404B01C0_Entry
{
    char aUnk00[0x08];                     // 0x00
    sub_00000001404B01C0_Part aParts[3];   // 0x08
};

// Destroys every entry of the range [pFirst, pLast).
// 0x00000001404B01C0
void sub_00000001404B01C0(sub_00000001404B01C0_Entry* pFirst, sub_00000001404B01C0_Entry* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~sub_00000001404B01C0_Entry();
}
