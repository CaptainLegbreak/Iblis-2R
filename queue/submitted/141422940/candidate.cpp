struct Element_141422940
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();   // 0x20
};

struct Group_141422940
{
    unsigned char aUnknown00[0x30];
    unsigned char nFlags;             // 0x30
    unsigned char aUnknown31[0x40 - 0x31];
    Element_141422940** ppElements;   // 0x40
    int nCount;                       // 0x48
};

// When flag 1 is set, true only if every element, checked from the last one back, reports ready.
// 0x0000000141422940
bool sub_0000000141422940(Group_141422940* pGroup)
{
    if (!(pGroup->nFlags & 1))
        return false;
    for (long long i = pGroup->nCount - 1; i >= 0; --i)
    {
        if (!pGroup->ppElements[i]->IsReady())
            return false;
    }
    return true;
}
