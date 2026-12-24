struct Item_1406B48B0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Reset();
};

struct List_1406B48B0
{
    Item_1406B48B0** ppItems;   // 0x00
    int nCount;                 // 0x08
};

// 0x00000001406B48B0
void sub_00000001406B48B0(List_1406B48B0* pThis)
{
    for (int i = 0; i < pThis->nCount; ++i)
        pThis->ppItems[i]->Reset();
    pThis->nCount = 0;
}
