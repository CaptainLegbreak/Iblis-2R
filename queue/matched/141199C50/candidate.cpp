struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Deletable_00000001406A4420
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x08];
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
    char unk0x28[0x18];
    IMessage** ppItems;                     // 0x40
    int nItems;                             // 0x48
};

extern Deletable_00000001406A4420* SubscribeRequest_default_instance_;   // 0x0000000141D20D38

// IsInitialized: both required fields must be set, each sub-message (or the default instance's) must be
// initialized, and every repeated item too.
// 0x0000000141199C50
bool sub_0000000141199C50(Deletable_00000001406A4420* pThis)
{
    if ((pThis->nHasBits & 6) != 6)
        return false;
    if ((pThis->nHasBits & 1) != 0)
    {
        IMessage* pChild = pThis->pFirst ? pThis->pFirst : SubscribeRequest_default_instance_->pFirst;
        if (!pChild->IsInitialized())
            return false;
    }
    const unsigned int nHasBits = pThis->nHasBits;
    const bool bHasSecond = ((nHasBits >> 1) & 1) != 0;
    if (bHasSecond)
    {
        IMessage* pChild = pThis->pSecond ? pThis->pSecond : SubscribeRequest_default_instance_->pSecond;
        if (!pChild->IsInitialized())
            return false;
    }
    for (int i = pThis->nItems - 1; i >= 0; --i)
    {
        if (!pThis->ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}
