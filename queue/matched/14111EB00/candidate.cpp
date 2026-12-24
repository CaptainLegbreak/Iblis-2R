struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_14111EB00
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x40 - 0x08];
    IMessage** ppItems;                     // 0x40
    int nItems;                             // 0x48
};

// 0x000000014111EB00
bool sub_000000014111EB00(Message_14111EB00* pThis)
{
    for (int i = pThis->nItems - 1; i >= 0; --i)
    {
        if (!pThis->ppItems[i]->IsInitialized())
            return false;
    }
    return true;
}
