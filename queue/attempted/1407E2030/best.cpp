// Walks the source's items (reading more as needed) for the last one of the definition's type that it accepts and
// whose size stays within the limit; the definition's own default is the fallback, null on a read error.
struct Layout_1407E2740
{
    char pad00[0x10];
    long long nType;                // 0x10
    short nExtra;                   // 0x18
};
struct Source_1407E2740
{
    void* pType;                    // 0x00
    char pad08[0x20];
    long long nCount;               // 0x28
};
long long sub_00000001407E2740(Layout_1407E2740* pLayout, Source_1407E2740* pSource);   // 0x00000001407E2740

struct Item_1407E2030
{
    virtual void Slot0();
    virtual Layout_1407E2740* GetLayout();  // 0x08
};

struct Definition_1407E2030
{
    virtual void Slot0();
    virtual bool Accepts(Item_1407E2030* pItem);   // 0x08
    char pad08[0x1C];
    int nType;                              // 0x24
    char pad28[0x90 - 0x28];
    Item_1407E2030 tDefault;                // 0x90
};

struct Reader_1407E2030
{
    void* pStream;                          // 0x00
    char pad08[0x28];
    Item_1407E2030** ppItems;               // 0x30
    char pad38[4];
    int nItems;                             // 0x3C
    int sub_00000001407E0CB0(int* pFirst, void** pSecond);   // 0x00000001407E0CB0
};

// 0x00000001407E2030
Item_1407E2030* sub_00000001407E2030(Reader_1407E2030* pReader, Definition_1407E2030* pDefinition, long long nLimit)
{
    Item_1407E2030* pResult = &pDefinition->tDefault;
    if (!pReader->pStream)
        return pResult;
    for (int i = 0;; ++i)
    {
        if (i >= pReader->nItems)
        {
            int nFirst;
            void* pSecond;
            const int nRead = pReader->sub_00000001407E0CB0(&nFirst, &pSecond);
            if (nRead > 0)
                return pResult;
            if (nRead < 0)
                return nullptr;
        }
        Item_1407E2030* pItem = pReader->ppItems[i];
        Layout_1407E2740* pLayout = pItem->GetLayout();
        if (pLayout->nType != pDefinition->nType)
            continue;
        if (pDefinition->Accepts(pItem))
        {
            if (nLimit < 0)
                return pItem;
            if (sub_00000001407E2740(pLayout, (Source_1407E2740*)pReader) > nLimit)
                return pResult;
            pResult = pItem;
        }
        else if (nLimit >= 0 && sub_00000001407E2740(pLayout, (Source_1407E2740*)pReader) > nLimit)
            return pResult;
    }
}
