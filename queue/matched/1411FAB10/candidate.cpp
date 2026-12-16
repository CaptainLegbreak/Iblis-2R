struct IMessage_1411FAB10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct D2Object140C60CC0Strc
{
    void* pVtbl;
    void* p8;
    unsigned char nHasBits;
    void* p18;
};

extern D2Object140C60CC0Strc* g_0000000141E0FDB8;   // 0x0000000141E0FDB8

// 0x00000001411FAB10
bool sub_00000001411FAB10(D2Object140C60CC0Strc* pThis)
{
    if (pThis->nHasBits & 1)
    {
        IMessage_1411FAB10* pOptions = (IMessage_1411FAB10*)(pThis->p18 ? pThis->p18 : g_0000000141E0FDB8->p18);
        if (!pOptions->IsInitialized())
            return false;
    }
    return true;
}
