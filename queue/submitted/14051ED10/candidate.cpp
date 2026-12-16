struct Inner
{
    Inner(const Inner& other);   // 0x0000000140237940
    unsigned long long aPad[7];
};

struct Entry
{
    int n0;
    Inner aInner[3];
};

// 0x000000014051ED10
Entry* sub_000000014051ED10(const Entry* pFirst, const Entry* pLast, Entry* pDest)
{
    for (; pFirst != pLast; ++pDest, ++pFirst)
    {
        pDest->Entry::Entry(*pFirst);
    }
    return pDest;
}
