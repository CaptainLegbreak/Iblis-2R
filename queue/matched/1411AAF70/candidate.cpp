struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_1411AAF70
{
    void* pVtbl;                            // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* p18;                              // 0x18
    IMessage* pFirst;                       // 0x20
    IMessage* pSecond;                      // 0x28
    IMessage* pThird;                       // 0x30
};

extern Message_1411AAF70* g_0000000141E0F9A8;   // 0x0000000141E0F9A8
// iblis: differs this is the message's default instance; the field reads need its type

// Whether each present sub-message field (default instance when unset) is itself initialized.
// 0x00000001411AAF70
bool sub_00000001411AAF70(Message_1411AAF70* pThis)
{
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        IMessage* pMessage = pThis->pFirst ? pThis->pFirst : g_0000000141E0F9A8->pFirst;
        if (!pMessage->IsInitialized())
            return false;
    }
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
    {
        IMessage* pMessage = pThis->pSecond ? pThis->pSecond : g_0000000141E0F9A8->pSecond;
        if (!pMessage->IsInitialized())
            return false;
    }
    if ((unsigned char)(pThis->nHasBits >> 3) & 1)
    {
        IMessage* pMessage = pThis->pThird ? pThis->pThird : g_0000000141E0F9A8->pThird;
        if (!pMessage->IsInitialized())
            return false;
    }
    return true;
}
