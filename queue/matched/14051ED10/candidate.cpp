struct Inner
{
    Inner(const Inner& other);   // 0x0000000140237940
    unsigned long long aPad[7];
};

struct sub_000000014051E4F0_Entry
{
    int n0;
    Inner aInner[3];
};

// 0x000000014051ED10
sub_000000014051E4F0_Entry* sub_000000014051ED10(const sub_000000014051E4F0_Entry* pFirst, const sub_000000014051E4F0_Entry* pLast, sub_000000014051E4F0_Entry* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->sub_000000014051E4F0_Entry::sub_000000014051E4F0_Entry(*pFirst);
    }
    return pDest;
}
