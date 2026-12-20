struct Entry_14057BEF0
{
    unsigned long long aData[16];
};

struct Array_14057BEF0
{
    Entry_14057BEF0* pData;                     // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

void sub_000000014057BEF0(Array_14057BEF0* pThis, unsigned long long nRequired);   // 0x000000014057BEF0

// Appends a copy of pEntry, which may be an entry of this array: its index is taken before the storage moves.
// 0x000000014057BDF0
void sub_000000014057BDF0(Array_14057BEF0* pThis, const Entry_14057BEF0* pEntry)
{
    unsigned long long nIndex = pEntry - pThis->pData;
    if (pThis->nSize == pThis->nCapacity)
        sub_000000014057BEF0(pThis, pThis->nCapacity + 1);
    Entry_14057BEF0* pDest = pThis->pData + pThis->nSize;
    if (nIndex < pThis->nSize)
        *pDest = pThis->pData[nIndex];
    else
        *pDest = *pEntry;
    ++pThis->nSize;
}
