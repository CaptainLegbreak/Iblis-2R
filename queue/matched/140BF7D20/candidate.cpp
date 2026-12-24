struct Element_141525470
{
    char aData[0x540];
};

void sub_000000014047E150(Element_141525470* pBegin, Element_141525470* pEnd);   // 0x000000014047E150

struct Array_140BF7D20
{
    Element_141525470* pData;               // 0x00
    unsigned long long nCount;              // 0x08

    void Add(const Element_141525470& tElement);   // 0x0000000140BF7DB0
    void Clear()
    {
        sub_000000014047E150(pData, pData + nCount);
        nCount = 0;
    }
};


struct Target_140BF7D20
{
    char unk0x00[0x30];
    Array_140BF7D20 tItems;                 // 0x30
};

struct Source_140BF7D20
{
    char unk0x000[0x150];
    Array_140BF7D20 tItems;                 // 0x150
};

struct Owner_140BF7D20
{
    char unk0x00[0x40];
    Target_140BF7D20* pTarget;              // 0x40
};

// Replaces the target's 0x540-byte items with copies of the source's.
// 0x0000000140BF7D20
void sub_0000000140BF7D20(Owner_140BF7D20* pThis, Source_140BF7D20* pSource)
{
    Target_140BF7D20* pTarget = pThis->pTarget;
    if (pTarget)
    {
        pTarget->tItems.Clear();
        for (unsigned long long i = 0; i < pSource->tItems.nCount; ++i)
            pTarget->tItems.Add(pSource->tItems.pData[i]);
    }
}
