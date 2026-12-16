struct IMessage1411E9190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message_1411E8820
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411E9190* pFirst;
    IMessage1411E9190* pSecond;
    IMessage1411E9190* pThird;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message_1411E8820* g_0000000141E0FD88;   // 0x0000000141E0FD88

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411E9190
bool sub_00000001411E9190(Message_1411E8820* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411E9190* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FD88->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411E9190* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FD88->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(2))
    {
        IMessage1411E9190* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E0FD88->pThird;
        if (!pThird->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
