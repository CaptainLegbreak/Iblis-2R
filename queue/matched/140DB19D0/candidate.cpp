struct sub_0000000140DB19D0_Item
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int Update();
};

struct sub_0000000140DB19D0_List
{
    unsigned char pad0[0xC0];
    int nItems;
    unsigned char padC4[4];
    sub_0000000140DB19D0_Item* apItems[1];
};

// 0x0000000140DB19D0
int sub_0000000140DB19D0(sub_0000000140DB19D0_List* pList)
{
    int nResult = 0;
    for (int i = 0; i < pList->nItems; ++i)
        nResult = pList->apItems[i]->Update();
    return nResult;
}
