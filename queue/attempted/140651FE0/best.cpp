bool sub_00000001400A62C0(bool bFlag);   // 0x00000001400A62C0

struct Table_140651FE0
{
    void** ppItems;     // 0x00
};

Table_140651FE0** sub_000000014063D720();   // 0x000000014063D720

struct Entry_140651FE0
{
    int n00;
    int nLocked;        // 0x04
    int nItem;          // 0x08
    bool bEnabled;      // 0x0C
};

struct Owner_140651FE0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B();
    virtual void Slot0C(); virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual int GetCount();                         // 0xC0
    char pad08[0x1F8];
    int nMode;                                      // 0x200
    char pad204[0x8C];
    Entry_140651FE0* pEntries;                      // 0x290
    int nEntries;                                   // 0x298

    void* GetItem(int nIndex);
};

// 0x0000000140651FE0
void* Owner_140651FE0::GetItem(int nIndex)
{
    void* pResult = nullptr;
    if (nMode == 5)
    {
        if (nIndex >= 0 && nIndex < nEntries)
        {
            Entry_140651FE0* pEntry = &pEntries[nIndex];
            if (pEntry->nLocked == 0)
            {
                Table_140651FE0* pTable = *sub_000000014063D720();
                if (pEntry->bEnabled && pTable)
                    pResult = pTable->ppItems[pEntry->nItem];
            }
        }
    }
    else if (sub_00000001400A62C0(false) && nMode == 0 && nIndex >= 0 && nIndex < GetCount())
    {
        Table_140651FE0* pTable = *sub_000000014063D720();
        if (pTable)
            pResult = pTable->ppItems[nIndex];
    }
    return pResult;
}
