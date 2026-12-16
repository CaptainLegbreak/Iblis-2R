struct TableSlot { bool bUsed; int nValue; int nKey; void* pReserved; };
struct SlotTable { TableSlot slots[8]; };

static inline bool IsSlotUsed(SlotTable* pTable, char nIndex)
{
    if ((unsigned char)nIndex > 7)
        return false;
    return pTable->slots[nIndex].bUsed;
}

static inline char FindFreeSlot(SlotTable* pTable)
{
    for (char i = 0; i < 8; ++i) {
        if (!IsSlotUsed(pTable, i))
            return i;
    }
    return -1;
}

// 0x140BB9140
char sub_0000000140BB9140(SlotTable* pTable, int nValue, int nKey)
{
    for (char i = 0; i < 8; ++i) {
        if (pTable->slots[(unsigned char)i].nKey == nKey && pTable->slots[(unsigned char)i].bUsed) {
            pTable->slots[(unsigned char)i].nValue = nValue;
            return i;
        }
    }
    char nFree = FindFreeSlot(pTable);
    if (nFree == -1)
        return -1;
    pTable->slots[nFree].bUsed = true;
    pTable->slots[nFree].nKey = nKey;
    pTable->slots[nFree].nValue = nValue;
    return nFree;
}
