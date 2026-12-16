struct Array_1404061B0
{
    unsigned long long* pData;              // 0x00
    unsigned long long nSize;               // 0x08

    unsigned long long* begin() { return pData; }
    unsigned long long* end() { return pData + nSize; }
};

inline unsigned long long* LowerBound(unsigned long long* pFirst, unsigned long long* pLast, unsigned long long nKey)
{
    while (pFirst != pLast)
    {
        unsigned long long* pMid = pFirst + (pLast - pFirst) / 2;
        if (*pMid < nKey)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    return pFirst;
}
struct Slot_1404061B0
{
    unsigned long long* pFirst;             // 0x00
    unsigned long long* pLast;              // 0x08
    unsigned long long nUnknown10;          // 0x10
    unsigned long long nUnknown18;          // 0x18
};
struct Owner_1404061B0
{
    void* pUnknown;                         // 0x00
    Array_1404061B0* pArray;                // 0x08
};

void sub_000000014023D3A0(Array_1404061B0* pArray, Slot_1404061B0* pSlot);   // 0x000000014023D3A0

// Adds the key to the sorted array unless a binary search finds it there already.
// 0x00000001404061B0
bool sub_00000001404061B0(Owner_1404061B0* pOwner, const unsigned long long* pKey)
{
    Array_1404061B0* pArray = pOwner->pArray;
    unsigned long long nKey = *pKey;
    unsigned long long* pFirst = LowerBound(pArray->begin(), pArray->end(), nKey);
    if (pFirst - pArray->pData != (long long)pArray->nSize && *pFirst == nKey)
        return true;
    Slot_1404061B0 tSlot;
    sub_000000014023D3A0(pArray, &tSlot);
    if (tSlot.pFirst == tSlot.pLast)
        *tSlot.pLast = nKey;
    else
        *tSlot.pFirst = nKey;
    return true;
}
