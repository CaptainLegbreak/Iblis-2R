struct Message_194F40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Owner_194F40
{
    char pad0[0x10];
    volatile unsigned int nHasBits;
    char pad14[4];
    Message_194F40* pChild;
};

extern Owner_194F40* g_0000000141E0F948;   // 0x0000000141E0F948

// 0x0000000141194F40
bool sub_0000000141194F40(Owner_194F40* pOwner)
{
    if (pOwner->nHasBits & 1)
    {
        Message_194F40* pChild = pOwner->pChild ? pOwner->pChild : g_0000000141E0F948->pChild;
        if (pChild->IsInitialized())
            return true;
    }
    return false;
}
