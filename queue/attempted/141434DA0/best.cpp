// One slot of an open-addressed table: the stored hash, then the key.
struct Slot_141434DA0
{
    int nHash;                 // 0x00
    int n04;
    void* p08;
    void* pKey;                // 0x10
};

// An open-addressed table probed with double hashing.
struct Table_141434DA0
{
    Slot_141434DA0* pSlots;                    // 0x00
    void* p08;
    bool (*pfnEqual)(void* pKey, void* pOther); // 0x10
    char aUnknown18[0x1C];
    int nSize;                                 // 0x34
};

// Finds the slot holding the key, or the slot a new key with this hash should use.
// 0x0000000141434DA0
Slot_141434DA0* sub_0000000141434DA0(Table_141434DA0* pTable, void* pKey, int nHash)
{
    Slot_141434DA0* pSlots = pTable->pSlots;
    nHash &= 0x7FFFFFFF;
    int nStep = 0;
    int nStart = (nHash ^ 0x4000000) % pTable->nSize;
    int nIndex = nStart;
    int nFree = -1;
    int nSlotHash;
    for (;;)
    {
        Slot_141434DA0& tSlot = pSlots[nIndex];
        nSlotHash = tSlot.nHash;
        if (nSlotHash == nHash && pTable->pfnEqual(pKey, tSlot.pKey))
            return &tSlot;
        if (nSlotHash != nHash && nSlotHash < 0)
        {
            if (nSlotHash == (int)0x80000001)
                break;
            if (nFree < 0)
                nFree = nIndex;
        }
        if (nStep == 0)
            nStep = nHash % (pTable->nSize - 1) + 1;
        nIndex = (nIndex + nStep) % pTable->nSize;
        if (nIndex == nStart)
            break;
    }
    if (nFree >= 0)
        nIndex = nFree;
    else if (nSlotHash != (int)0x80000001)
        return nullptr;
    return &pSlots[nIndex];
}
