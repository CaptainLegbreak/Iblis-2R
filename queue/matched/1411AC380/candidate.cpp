struct IMessage1411AC380
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message1411AC380
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411AC380* pFirst;
    IMessage1411AC380* pSecond;
    IMessage1411AC380* pThird;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message1411AC380* g_0000000141E0F9E8;   // 0x0000000141E0F9E8

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411AC380
bool sub_00000001411AC380(Message1411AC380* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411AC380* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0F9E8->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411AC380* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0F9E8->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(2))
    {
        IMessage1411AC380* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E0F9E8->pThird;
        if (!pThird->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
