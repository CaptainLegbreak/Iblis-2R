struct Element_141334440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();   // 0x20
};

struct Group_141334440
{
    unsigned char aUnknown00[0x50];
    Element_141334440** ppElements;   // 0x50
    int nCount;                       // 0x58
};

// True when every element, checked from the last one back, reports ready.
// 0x0000000141334440
bool sub_0000000141334440(Group_141334440* pGroup)
{
    for (long long i = pGroup->nCount - 1; i >= 0; --i)
    {
        if (!pGroup->ppElements[i]->IsReady())
            return false;
    }
    return true;
}
