struct Item_141427D90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Group_141427D90
{
    char aUnk000[0x30];
    unsigned int nState : 2;    // 0x30
    unsigned int nRest : 30;
    char aUnk034[0xC];
    Item_141427D90** ppItems;   // 0x40
    int nCount;                 // 0x48
};

// 0x0000000141427D90
bool sub_0000000141427D90(Group_141427D90* pGroup)
{
    if (pGroup->nState != 3)
        return false;
    for (long long i = pGroup->nCount - 1; i >= 0; --i)
    {
        if (!pGroup->ppItems[i]->IsReady())
            return false;
    }
    return true;
}
