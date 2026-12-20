struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_1411A31C0
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x40 - 0x08];
    IMessage** ppItems;                     // 0x40
    int nItems;                             // 0x48
};

// 0x00000001411A31C0
bool sub_00000001411A31C0(Message_1411A31C0* pThis)
{
    for (int i = pThis->nItems - 1; i >= 0; --i)
    {
        if (!pThis->ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}
