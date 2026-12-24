struct Item_141398F60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Group_141398F60
{
    char aUnk000[0x30];
    unsigned int nState : 2;    // 0x30
    unsigned int nRest : 30;
    char aUnk034[0xC];
    Item_141398F60** ppItems;   // 0x40
    int nCount;                 // 0x48
};

// 0x0000000141398F60
bool sub_0000000141398F60(Group_141398F60* pGroup)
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
