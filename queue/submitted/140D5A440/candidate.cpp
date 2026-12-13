struct Item_140D5A440
{
    char aPad00[0x80];
    int nValue;                             // 0x80
};

struct Slot_140D5A440
{
    Item_140D5A440* pItem;                  // 0x00
    void* p08;                              // 0x08
};

struct Table_140D5A440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsReady();
    char aPad08[0x158 - 8];
    Slot_140D5A440* pSlots;                 // 0x158
    unsigned long long nSlots;              // 0x160

    bool GetValue(unsigned int nIndex, int* pValue);
};

// Reads the value of the item in slot nIndex; false when the table isn't ready, the index is out of range, the slot
// is empty or there is nowhere to write.
// 0x0000000140D5A440
bool Table_140D5A440::GetValue(unsigned int nIndex, int* pValue)
{
    if (!IsReady())
        return false;
    if (nIndex >= nSlots)
        return false;
    Item_140D5A440* pItem = pSlots[nIndex].pItem;
    if (!pItem || !pValue)
        return false;
    *pValue = pItem->nValue;
    return true;
}
