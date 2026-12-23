// Emits every item in the builder's inline item list into the second section, adding up the item and vertex counts; always succeeds.
struct Item_140EF93E0
{
    char aUnk00[0x10];
    unsigned int nCount;                    // 0x10
};

struct Target_140EF93E0
{
    char aUnk00[0x18];
    char aSection18[0x18];                  // 0x18
    char aSection30[0x18];                  // 0x30
};

struct Builder_140EF93E0
{
    char aUnk00[0x60];
    unsigned int nItems;                    // 0x60
    char aInline64[0x14];                   // 0x64, items aligned up to 8
    Target_140EF93E0* pTarget;              // 0x78
    char aState80[0x10];                    // 0x80
    Item_140EF93E0* pCurrent;               // 0x90
    unsigned int nTotal;                    // 0x98
    unsigned int nTotal3;                   // 0x9C

    Item_140EF93E0** Items() { return (Item_140EF93E0**)(((unsigned long long)aInline64 + 7) & ~7ull); }
};

struct Set_0000000140EE9210;
void sub_0000000140EF9510(Set_0000000140EE9210* pSet, void* pArg);   // 0x0000000140EF9510

// 0x0000000140EF93E0
bool sub_0000000140EF93E0(Builder_140EF93E0* pBuilder)
{
    for (unsigned int i = 0; i < pBuilder->nItems; ++i)
    {
        Item_140EF93E0* pItem = pBuilder->Items()[i];
        unsigned int nCount = pItem->nCount;
        pBuilder->pCurrent = pItem;
        sub_0000000140EF9510((Set_0000000140EE9210*)pBuilder->pTarget->aSection30, pBuilder->aState80);
        pBuilder->nTotal += nCount;
        pBuilder->nTotal3 += nCount * 3;
    }
    return true;
}
