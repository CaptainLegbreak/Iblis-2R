struct Item_00000001401B8EC0 { char pad0[8]; unsigned int nValue; };
struct Best_00000001401B8EC0
{
    Item_00000001401B8EC0* pFirst;
    unsigned int nFirst;
    char padC[4];
    Item_00000001401B8EC0* pSecond;
    unsigned int nSecond;
    unsigned int nMin;
    int nCount;
};
struct Object_00000001401B8EC0 { char pad0[0x10]; Best_00000001401B8EC0* pBest; };

// 0x00000001401B8EC0
int sub_00000001401B8EC0(Object_00000001401B8EC0* pObject, Item_00000001401B8EC0* pItem)
{
    Best_00000001401B8EC0* pBest = pObject->pBest;
    unsigned int nValue = 0xFFFFFFFF;
    if (pItem)
        nValue = pItem->nValue;
    if (nValue > pBest->nMin && nValue < pBest->nFirst)
    {
        ++pBest->nCount;
        pBest->nFirst = nValue;
        pBest->pFirst = pItem;
        return 1;
    }
    if (nValue <= pBest->nSecond)
    {
        pBest->nSecond = nValue;
        pBest->pSecond = pItem;
    }
    ++pBest->nCount;
    return 1;
}
