struct IMessage1411F1A90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message1411F1A90
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411F1A90* pField0;  // 0x18
    IMessage1411F1A90* pField1;  // 0x20
    IMessage1411F1A90* pField2;  // 0x28
    IMessage1411F1A90* pField3;  // 0x30

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message1411F1A90* g_0000000141E0FC88;   // 0x0000000141E0FC88

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411F1A90
bool sub_00000001411F1A90(Message1411F1A90* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411F1A90* p = pMessage->pField0 ? pMessage->pField0 : g_0000000141E0FC88->pField0;
        if (!p->IsInitialized())
            return false;
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411F1A90* p = pMessage->pField1 ? pMessage->pField1 : g_0000000141E0FC88->pField1;
        if (!p->IsInitialized())
            return false;
    }
    if (pMessage->HasBit(2))
    {
        IMessage1411F1A90* p = pMessage->pField2 ? pMessage->pField2 : g_0000000141E0FC88->pField2;
        if (!p->IsInitialized())
            return false;
    }
    if (pMessage->HasBit(3))
    {
        IMessage1411F1A90* p = pMessage->pField3 ? pMessage->pField3 : g_0000000141E0FC88->pField3;
        if (!p->IsInitialized())
            return false;
    }
    return true;
}
