struct Message_17BEC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Owner_17BEC0
{
    char pad0[0x10];
    volatile unsigned int nHasBits;
    char pad14[0xC];
    Message_17BEC0* pChild;
};

extern Owner_17BEC0* g_0000000141E0F928;   // 0x0000000141E0F928

// 0x000000014117BEC0
bool sub_000000014117BEC0(Owner_17BEC0* pOwner)
{
    unsigned int nBits = pOwner->nHasBits >> 1;
    if (nBits & 1)
    {
        Message_17BEC0* pChild = pOwner->pChild ? pOwner->pChild : g_0000000141E0F928->pChild;
        if (!pChild->IsInitialized())
            return false;
    }
    return true;
}
