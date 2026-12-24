struct Inner
{
    Inner(const Inner& other);   // 0x00000001401F2C90
    unsigned long long aPad[7];
};

struct sub_00000001404B01C0_Entry
{
    int n0;
    Inner aInner[3];
};

// 0x00000001404B09E0
sub_00000001404B01C0_Entry* sub_00000001404B09E0(const sub_00000001404B01C0_Entry* pFirst, const sub_00000001404B01C0_Entry* pLast, sub_00000001404B01C0_Entry* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->sub_00000001404B01C0_Entry::sub_00000001404B01C0_Entry(*pFirst);
    }
    return pDest;
}
