struct Item_00000001404D6090
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Update();
};
struct List_00000001404D6090 { Item_00000001404D6090** pItems; unsigned long long nCount; };

// 0x00000001404D6090
void sub_00000001404D6090(List_00000001404D6090* pList)
{
    Item_00000001404D6090** pIt = pList->pItems;
    Item_00000001404D6090** pEnd = pIt + pList->nCount;
    for (; pIt != pEnd; ++pIt)
        (*pIt)->Update();
}
