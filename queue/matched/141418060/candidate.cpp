struct Element_141418060
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();   // 0x20
};

struct Group_141418060
{
    unsigned char aUnknown00[0x30];
    unsigned char nFlags;             // 0x30
    unsigned char aUnknown31[0x38 - 0x31];
    Element_141418060** ppElements;   // 0x38
    int nCount;                       // 0x40
};

// When flag 2 is set, true only if every element, checked from the last one back, reports ready.
// 0x0000000141418060
bool sub_0000000141418060(Group_141418060* pGroup)
{
    if (!(pGroup->nFlags & 2))
        return false;
    for (long long i = pGroup->nCount - 1; i >= 0; --i)
    {
        if (!pGroup->ppElements[i]->IsReady())
            return false;
    }
    return true;
}
