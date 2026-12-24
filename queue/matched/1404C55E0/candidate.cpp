struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1404C9D90
{
    char aData[0x2A8];
};
Object_1404C9D90* sub_00000001404C9D90(Object_1404C9D90* pThis, Object_1404C9D90* pOther);   // 0x00000001404C9D90
void sub_00000001404C1DC0(Object_1404C9D90* pBody);   // 0x00000001404C1DC0
// iblis: differs the element body it destroys, seen here as this array's body type

struct Element_1404C55E0
{
    unsigned long long nKey;                // 0x00
    Object_1404C9D90 tBody;                   // 0x08
};

struct Array_1404C6710
{
    Element_1404C55E0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Element_1404C55E0* begin() { return pData; }
    Element_1404C55E0* end() { return pData + nCount; }
};
void* sub_00000001404C6710(Array_1404C6710* pArray, unsigned long long nRequired);   // 0x00000001404C6710

// reserve(): when the capacity is short, moves the elements into a larger block, destroys the old ones and frees the
// old block if it was owned.
// 0x00000001404C55E0
void sub_00000001404C55E0(Array_1404C6710* pArray, unsigned long long nRequired)
{
    if (nRequired <= pArray->nCapacity)
        return;
    Element_1404C55E0* pNew = static_cast<Element_1404C55E0*>(sub_00000001404C6710(pArray, nRequired));
    Element_1404C55E0* pOut = pNew;
    for (Element_1404C55E0 *p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p, ++pOut)
    {
        pOut->nKey = p->nKey;
        sub_00000001404C9D90(&pOut->tBody, &p->tBody);
    }
    for (Element_1404C55E0& tElement : *pArray)
        sub_00000001404C1DC0(&tElement.tBody);
    if (!pArray->bNotOwned)
    {
        Element_1404C55E0* pOld = pArray->pData;
        sub_0000000140B3AC60()->Free(pOld);
    }
    pArray->pData = pNew;
    pArray->bNotOwned = 0;
}
