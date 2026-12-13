struct Entry_140250C10
{
    int n00;
    int nValue;                    // 0x04
};
Entry_140250C10* sub_0000000140250C10(void* pTable, int nKey);   // 0x0000000140250C10

struct Item_140250EA0
{
    char pad00[5];
    unsigned char nFlags;          // 0x05
    char pad06[0x0E];
    unsigned char nShift;          // 0x14
    char pad15[0x13];
    int nMinimum;                  // 0x28
};

struct Context_140250EA0
{
    char pad00[0x1C];
    int n1C;                       // 0x1C
    char pad20[0x10];
    char tTable[0xB0];             // 0x30
    int* pMode;                    // 0xE0
};

static inline bool IsLocal_140250EA0(Context_140250EA0* pContext)
{
    if (!pContext->pMode)
        return false;
    if (*pContext->pMode == 0)
        return true;
    return *pContext->pMode == 1;
}

// Looks up a value by key; for flagged items in mode 0 or 1 it is raised to the item's minimum, shifted.
// 0x0000000140250EA0
int sub_0000000140250EA0(Context_140250EA0* pContext, int nKey, Item_140250EA0* pItem)
{
    Entry_140250C10* pEntry = sub_0000000140250C10(pContext->tTable, nKey);
    if (!pEntry)
        return 0;
    int nValue = pEntry->nValue;
    if (pItem && (pItem->nFlags & 2) && pContext->n1C < 0 && IsLocal_140250EA0(pContext) && nValue < pItem->nMinimum)
        nValue = pItem->nMinimum << pItem->nShift;
    return nValue;
}
