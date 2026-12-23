struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_140538630
{
    char aData[0x2A8];
};
Object_140538630* sub_0000000140538630(Object_140538630* pThis, Object_140538630* pOther);   // 0x0000000140538630
void sub_0000000140530660(Object_140538630* pBody);   // 0x0000000140530660
// iblis: differs the element body it destroys, seen here as this array's body type

struct Element_140533E80
{
    unsigned long long nKey;                // 0x00
    Object_140538630 tBody;                   // 0x08
};

struct Array_140534FB0
{
    Element_140533E80* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_140533E80* begin() { return pData; }
    Element_140533E80* end() { return pData + nCount; }
};
void* sub_0000000140534FB0(Array_140534FB0* pArray, unsigned long long nRequired);   // 0x0000000140534FB0

// reserve(): when the capacity is short, moves the elements into a larger block, destroys the old ones and frees the
// old block if it was owned.
// 0x0000000140533E80
void sub_0000000140533E80(Array_140534FB0* pArray, unsigned long long nRequired)
{
    if (nRequired <= pArray->nCapacity)
        return;
    Element_140533E80* pNew = static_cast<Element_140533E80*>(sub_0000000140534FB0(pArray, nRequired));
    Element_140533E80* pOut = pNew;
    for (Element_140533E80 *p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pOut)
    {
        pOut->nKey = p->nKey;
        sub_0000000140538630(&pOut->tBody, &p->tBody);
    }
    for (Element_140533E80& tElement : *pArray)
        sub_0000000140530660(&tElement.tBody);
    if (!pArray->bNotOwned)
    {
        Element_140533E80* pOld = pArray->pData;
        sub_0000000140BB4BD0()->Free(pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
}
