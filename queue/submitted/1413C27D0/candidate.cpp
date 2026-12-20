struct Element_1413C27D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();   // 0x20
};

struct Group_1413C27D0
{
    unsigned char aUnknown00[0x50];
    Element_1413C27D0** ppElements;   // 0x50
    int nCount;                       // 0x58
};

// True when every element, checked from the last one back, reports ready.
// 0x00000001413C27D0
bool sub_00000001413C27D0(Group_1413C27D0* pGroup)
{
    for (long long i = pGroup->nCount - 1; i >= 0; --i)
    {
        if (!pGroup->ppElements[i]->IsReady())
            return false;
    }
    return true;
}
