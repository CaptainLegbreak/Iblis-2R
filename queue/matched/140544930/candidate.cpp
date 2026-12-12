struct Item_0000000140544930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Update();
};
struct List_0000000140544930 { Item_0000000140544930** pItems; unsigned long long nCount; };

// 0x0000000140544930
void sub_0000000140544930(List_0000000140544930* pList)
{
    Item_0000000140544930** pIt = pList->pItems;
    Item_0000000140544930** pEnd = pIt + pList->nCount;
    for (; pIt != pEnd; ++pIt)
        (*pIt)->Update();
}
