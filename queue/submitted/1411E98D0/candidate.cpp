struct Message_1411E98D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Owner_1411E98D0
{
    char pad0[0x10];
    unsigned int nHasBits;                  // 0x10
    char pad14[0x4];
    Message_1411E98D0* pFirst;                     // 0x18
    Message_1411E98D0* pSecond;                    // 0x20
};

// The default instance.
extern Owner_1411E98D0* g_0000000141E0FD28;   // 0x0000000141E0FD28

// 0x00000001411E98D0
bool sub_00000001411E98D0(Owner_1411E98D0* pOwner)
{
    if (pOwner->nHasBits & 1)
    {
        Message_1411E98D0* pFirst = pOwner->pFirst ? pOwner->pFirst : g_0000000141E0FD28->pFirst;
        if (!pFirst->IsInitialized())
            return false;
    }
    unsigned int nBits = *reinterpret_cast<volatile unsigned int*>(&pOwner->nHasBits) >> 1;
    if (nBits & 1)
    {
        Message_1411E98D0* pSecond = pOwner->pSecond ? pOwner->pSecond : g_0000000141E0FD28->pSecond;
        if (!pSecond->IsInitialized())
            return false;
    }
    return true;
}
