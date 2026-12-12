struct Range
{
    void* pFirst;
    void* pLast;
    void* pEnd;
    void* pExtra;
};

struct Owner
{
    char aPadding[0xB8];
    Range tRange;
};

// 0x000000014131F9F0
Range* sub_000000014131F9F0(Owner* pOwner, Range* pResult)
{
    const Range tTaken = pOwner->tRange;
    pOwner->tRange.pFirst = nullptr;
    pOwner->tRange.pLast = nullptr;
    pOwner->tRange.pEnd = nullptr;
    pOwner->tRange.pExtra = nullptr;
    *pResult = tTaken;
    return pResult;
}
