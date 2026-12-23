bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230

struct Table_1406C1920
{
    void** ppItems;     // 0x00
};

Table_1406C1920** sub_00000001406ACEE0();   // 0x00000001406ACEE0

struct Entry_1406C1920
{
    int n00;
    int nLocked;        // 0x04
    int nItem;          // 0x08
    bool bEnabled;      // 0x0C
};

struct Owner_1406C1920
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
    Entry_1406C1920* pEntries;                      // 0x290
    int nEntries;                                   // 0x298

    void* GetItem(int nIndex);
};

// 0x00000001406C1920
void* Owner_1406C1920::GetItem(int nIndex)
{
    void* pResult = nullptr;
    if (nMode == 5)
    {
        if (nIndex >= 0 && nIndex < nEntries)
        {
            Entry_1406C1920* pEntry = &pEntries[nIndex];
            if (pEntry->nLocked == 0)
            {
                Table_1406C1920* pTable = *sub_00000001406ACEE0();
                if (pEntry->bEnabled && pTable)
                    pResult = pTable->ppItems[pEntry->nItem];
            }
        }
    }
    else if (sub_00000001400BD230(false) && nMode == 0 && nIndex >= 0 && nIndex < GetCount())
    {
        Table_1406C1920* pTable = *sub_00000001406ACEE0();
        if (pTable)
            pResult = pTable->ppItems[nIndex];
    }
    return pResult;
}
