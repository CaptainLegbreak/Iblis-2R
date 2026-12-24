// Emits every item in the builder's inline item list into the second section, adding up the item and vertex counts; always succeeds.
struct Item_140E750B0
{
    char aUnk00[0x10];
    unsigned int nCount;                    // 0x10
};

struct Target_140E750B0
{
    char aUnk00[0x18];
    char aSection18[0x18];                  // 0x18
    char aSection30[0x18];                  // 0x30
};

struct Builder_140E750B0
{
    char aUnk00[0x60];
    unsigned int nItems;                    // 0x60
    char aInline64[0x14];                   // 0x64, items aligned up to 8
    Target_140E750B0* pTarget;              // 0x78
    char aState80[0x10];                    // 0x80
    Item_140E750B0* pCurrent;               // 0x90
    unsigned int nTotal;                    // 0x98
    unsigned int nTotal3;                   // 0x9C

    Item_140E750B0** Items() { return (Item_140E750B0**)(((unsigned long long)aInline64 + 7) & ~7ull); }
};

struct Set_0000000140E64EE0;
void sub_0000000140E751E0(Set_0000000140E64EE0* pSet, void* pArg);   // 0x0000000140E751E0

// 0x0000000140E750B0
bool sub_0000000140E750B0(Builder_140E750B0* pBuilder)
{
    for (unsigned int i = 0; i < pBuilder->nItems; ++i)
    {
        Item_140E750B0* pItem = pBuilder->Items()[i];
        unsigned int nCount = pItem->nCount;
        pBuilder->pCurrent = pItem;
        sub_0000000140E751E0((Set_0000000140E64EE0*)pBuilder->pTarget->aSection30, pBuilder->aState80);
        pBuilder->nTotal += nCount;
        pBuilder->nTotal3 += nCount * 3;
    }
    return true;
}
