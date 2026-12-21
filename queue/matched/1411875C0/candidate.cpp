struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_141185B40;
extern Message_141185B40* g_0000000141E0F940;   // 0x0000000141E0F940

struct Message_1411875C0
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x08];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    IMessage* pSub;                         // 0x18
    char unk0x20[0x10];
    IMessage** ppItems;                     // 0x30
    int nItems;                             // 0x38
    char unk0x3C[0x24];
    IMessage** ppItems2;                    // 0x60
    int nItems2;                            // 0x68
};

// IsInitialized: the optional sub-message (or the default instance's) and every item of both repeated fields.
// 0x00000001411875C0
bool sub_00000001411875C0(Message_1411875C0* pThis)
{
    if (pThis->nHasBits & 1)
    {
        IMessage* pSub = pThis->pSub;
        if (!pSub)
            pSub = ((Message_1411875C0*)g_0000000141E0F940)->pSub;
        if (!pSub->IsInitialized())
            return false;
    }
    for (int i = pThis->nItems - 1; i >= 0; --i)
    {
        if (!pThis->ppItems[i]->IsInitialized())
            return false;
    }
    for (int i = pThis->nItems2 - 1; i >= 0; --i)
    {
        if (!pThis->ppItems2[i]->IsInitialized())
            return false;
    }
    return true;
}
