struct Message_1411ED140
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Owner_1411ED140
{
    char pad0[0x10];
    unsigned int nHasBits;                  // 0x10
    char pad14[0x4];
    Message_1411ED140* pFirst;                     // 0x18
    Message_1411ED140* pSecond;                    // 0x20
};

// The default instance.
extern Owner_1411ED140* g_0000000141E0FD38;   // 0x0000000141E0FD38

// 0x00000001411ED140
bool sub_00000001411ED140(Owner_1411ED140* pOwner)
{
    if (pOwner->nHasBits & 1)
    {
        Message_1411ED140* pFirst = pOwner->pFirst ? pOwner->pFirst : g_0000000141E0FD38->pFirst;
        if (!pFirst->IsInitialized())
            return false;
    }
    unsigned int nBits = *reinterpret_cast<volatile unsigned int*>(&pOwner->nHasBits) >> 1;
    if (nBits & 1)
    {
        Message_1411ED140* pSecond = pOwner->pSecond ? pOwner->pSecond : g_0000000141E0FD38->pSecond;
        if (!pSecond->IsInitialized())
            return false;
    }
    return true;
}
