struct Element_1415B3BF0
{
    char aData[0x540];
};

void sub_00000001404CA580(Element_1415B3BF0* pBegin, Element_1415B3BF0* pEnd);   // 0x00000001404CA580

struct Array_140C73170
{
    Element_1415B3BF0* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    void Add(const Element_1415B3BF0& tElement);   // 0x0000000140C73200
    void Clear()
    {
        sub_00000001404CA580(pData, pData + nCount);
        nCount = 0;
    }
};


struct Target_140C73170
{
    char unk0x00[0x30];
    Array_140C73170 tItems;                 // 0x30
};

struct Source_140C73170
{
    char unk0x000[0x150];
    Array_140C73170 tItems;                 // 0x150
};

struct Owner_140C73170
{
    char unk0x00[0x40];
    Target_140C73170* pTarget;              // 0x40
};

// Replaces the target's 0x540-byte items with copies of the source's.
// 0x0000000140C73170
void sub_0000000140C73170(Owner_140C73170* pThis, Source_140C73170* pSource)
{
    Target_140C73170* pTarget = pThis->pTarget;
    if (pTarget)
    {
        pTarget->tItems.Clear();
        for (unsigned long long i = 0; i < pSource->tItems.nCount; ++i)
            pTarget->tItems.Add(pSource->tItems.pData[i]);
    }
}
