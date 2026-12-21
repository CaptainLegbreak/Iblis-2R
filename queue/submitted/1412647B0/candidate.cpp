struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Deletable_0000000141262E60;
extern Deletable_0000000141262E60* g_0000000141E10218;   // 0x0000000141E10218

struct Message_1412647B0
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x08];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
    IMessage** ppItems;                     // 0x28
    int nItems;                             // 0x30
};

// IsInitialized: both optional sub-messages that are set (or the default instance's) and every repeated item.
// 0x00000001412647B0
bool sub_00000001412647B0(Message_1412647B0* pThis)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        IMessage* pSub = pThis->pFirst;
        if (!pSub)
            pSub = ((Message_1412647B0*)g_0000000141E10218)->pFirst;
        if (!pSub->IsInitialized())
            return false;
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        IMessage* pSub = pThis->pSecond;
        if (!pSub)
            pSub = ((Message_1412647B0*)g_0000000141E10218)->pSecond;
        if (!pSub->IsInitialized())
            return false;
    }
    for (int i = pThis->nItems - 1; i >= 0; --i)
    {
        if (!pThis->ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}
