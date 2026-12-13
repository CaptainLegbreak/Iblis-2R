struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_141199870
{
    void* pVtbl;                            // 0x00
    void* p8;                               // 0x08
    unsigned char nHasBits;                 // 0x10
    char unk0x11[0x18 - 0x11];
    IMessage** ppItems;                     // 0x18
    int nItems;                             // 0x20
};

// 0x0000000141199870
bool sub_0000000141199870(Message_141199870* pThis)
{
    if (pThis->nHasBits & 1)
    {
        for (int i = pThis->nItems - 1; i >= 0; --i)
        {
            if (!pThis->ppItems[i]->IsInitialized())
                return false;
        }
        return true;
    }
    return false;
}
