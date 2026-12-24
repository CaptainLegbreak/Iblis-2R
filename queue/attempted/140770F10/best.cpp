// Walks the source's items (reading more as needed) for the last one of the definition's type that it accepts and
// whose size stays within the limit; the definition's own default is the fallback, null on a read error.
struct Layout_140771620
{
    char pad00[0x10];
    long long nType;                // 0x10
    short nExtra;                   // 0x18
};
struct Source_140771620
{
    void* pType;                    // 0x00
    char pad08[0x20];
    long long nCount;               // 0x28
};
long long sub_0000000140771620(Layout_140771620* pLayout, Source_140771620* pSource);   // 0x0000000140771620

struct Item_140770F10
{
    virtual void Slot0();
    virtual Layout_140771620* GetLayout();  // 0x08
};

struct Definition_140770F10
{
    virtual void Slot0();
    virtual bool Accepts(Item_140770F10* pItem);   // 0x08
    char pad08[0x1C];
    int nType;                              // 0x24
    char pad28[0x90 - 0x28];
    Item_140770F10 tDefault;                // 0x90
};

struct Reader_140770F10
{
    void* pStream;                          // 0x00
    char pad08[0x28];
    Item_140770F10** ppItems;               // 0x30
    char pad38[4];
    int nItems;                             // 0x3C
    int sub_000000014076FB90(int* pFirst, void** pSecond);   // 0x000000014076FB90
};

// 0x0000000140770F10
Item_140770F10* sub_0000000140770F10(Reader_140770F10* pReader, Definition_140770F10* pDefinition, long long nLimit)
{
    Item_140770F10* pResult = &pDefinition->tDefault;
    if (!pReader->pStream)
        return pResult;
    for (int i = 0;; ++i)
    {
        if (i >= pReader->nItems)
        {
            int nFirst;
            void* pSecond;
            const int nRead = pReader->sub_000000014076FB90(&nFirst, &pSecond);
            if (nRead > 0)
                return pResult;
            if (nRead < 0)
                return nullptr;
        }
        Item_140770F10* pItem = pReader->ppItems[i];
        Layout_140771620* pLayout = pItem->GetLayout();
        if (pLayout->nType != pDefinition->nType)
            continue;
        if (pDefinition->Accepts(pItem))
        {
            if (nLimit < 0)
                return pItem;
            if (sub_0000000140771620(pLayout, (Source_140771620*)pReader) > nLimit)
                return pResult;
            pResult = pItem;
        }
        else if (nLimit >= 0 && sub_0000000140771620(pLayout, (Source_140771620*)pReader) > nLimit)
            return pResult;
    }
}
