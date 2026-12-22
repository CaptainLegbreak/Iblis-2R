struct Message_141194580
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Holder_141194580
{
    void* pVtable;                // 0x00
    char pad08[0x8];
    unsigned int nHasBits;        // 0x10
    char pad14[0x4];
    Message_141194580* pFirst;    // 0x18
    Message_141194580* pSecond;   // 0x20
};

extern void* g_0000000141E0F978;   // 0x0000000141E0F978

// Both required fields are set and both child messages that are present are initialized.
// 0x0000000141194580
bool sub_0000000141194580(Holder_141194580* pHolder)
{
    if ((pHolder->nHasBits & 3) != 3)
        return false;
    if ((pHolder->nHasBits & 1) != 0)
    {
        Message_141194580* pChild = pHolder->pFirst ? pHolder->pFirst : ((Holder_141194580*)g_0000000141E0F978)->pFirst;
        if (!pChild->IsInitialized())
            return false;
    }
    const unsigned int nHasBits = pHolder->nHasBits;
    const bool bHasSecond = ((nHasBits >> 1) & 1) != 0;
    if (bHasSecond)
    {
        Message_141194580* pChild = pHolder->pSecond ? pHolder->pSecond : ((Holder_141194580*)g_0000000141E0F978)->pSecond;
        if (!pChild->IsInitialized())
            return false;
    }
    return true;
}
