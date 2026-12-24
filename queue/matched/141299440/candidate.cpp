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

// 0x0000000141299440
Range* sub_0000000141299440(Owner* pOwner, Range* pResult)
{
    const Range tTaken = pOwner->tRange;
    pOwner->tRange.pFirst = nullptr;
    pOwner->tRange.pLast = nullptr;
    pOwner->tRange.pEnd = nullptr;
    pOwner->tRange.pExtra = nullptr;
    *pResult = tTaken;
    return pResult;
}
