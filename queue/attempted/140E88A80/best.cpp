struct Block_1408CA840
{
    float aValues[6];
};
typedef __declspec(align(16)) Block_1408CA840 AlignedBlock_140E88A80;
extern AlignedBlock_140E88A80 g_0000000141EA7150;   // 0x0000000141EA7150

struct Handle_0000000140E89EE0;
Handle_0000000140E89EE0* sub_0000000140E89EE0(Handle_0000000140E89EE0* pThis);   // 0x0000000140E89EE0

struct Entry_140E88A80
{
    char aUnk00[0x08];
    int n08;                            // 0x08
    char aUnk0C[0x04];
    int n10;                            // 0x10
    char aUnk14[0x04];
};

struct Item_140E88A80
{
    char aData[0x40];
};

struct ItemArray_140E88A80
{
    Item_140E88A80* pData;
    int nCount;

    void SetCount(int nNewCount)
    {
        int nDelta = nNewCount - nCount;
        if (nDelta < 0)
        {
            Item_140E88A80* pItem = &pData[(long long)nDelta + (unsigned int)nCount];
            unsigned long long n = (unsigned int)-nDelta;
            do
            {
                sub_0000000140E89EE0(reinterpret_cast<Handle_0000000140E89EE0*>(pItem));
                ++pItem;
            } while (--n);
        }
        nCount = nNewCount;
    }
};

struct Owner_140E88A80
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual bool IsLocked();
    Block_1408CA840 tBlock;             // 0x08
    int n20;                            // 0x20
    char aUnk24[0x0C];
    int n30;                            // 0x30
    char aUnk34[0x04];
    unsigned int nEntries;              // 0x38
    char aUnk3C[0x04];
    Entry_140E88A80* pEntries;          // 0x40
    char aUnk48[0x10];
    int n58;                            // 0x58
    char aUnk5C[0x04];
    ItemArray_140E88A80 tItems;         // 0x60
};

// Resets the owner unless it is locked: default block, cleared entries, and every item destroyed.
// 0x0000000140E88A80
void sub_0000000140E88A80(Owner_140E88A80* pThis)
{
    if (pThis->IsLocked())
        return;
    pThis->tBlock = g_0000000141EA7150;
    pThis->n30 = 0;
    for (unsigned int i = 0; i < pThis->nEntries; ++i)
    {
        Entry_140E88A80* pEntry = &pThis->pEntries[i];
        pEntry->n10 = 0;
        pEntry->n08 = 0;
    }
    pThis->nEntries = 0;
    pThis->n58 = 0;
    pThis->tItems.SetCount(0);
    pThis->n20 = 0;
}
