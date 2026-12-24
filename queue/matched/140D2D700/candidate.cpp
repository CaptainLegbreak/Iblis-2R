struct sub_0000000140D2D700_Item
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual int Update();
};

struct sub_0000000140D2D700_List
{
    unsigned char pad0[0xC0];
    int nItems;
    unsigned char padC4[4];
    sub_0000000140D2D700_Item* apItems[1];
};

// 0x0000000140D2D700
int sub_0000000140D2D700(sub_0000000140D2D700_List* pList)
{
    int nResult = 0;
    for (int i = 0; i < pList->nItems; ++i)
        nResult = pList->apItems[i]->Update();
    return nResult;
}
