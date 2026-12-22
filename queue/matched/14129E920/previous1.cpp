struct IMessage14129E920
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message14129E920
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage14129E920* pFirst;
    IMessage14129E920* pSecond;
    IMessage14129E920* pThird;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message14129E920* g_0000000141E10448;   // 0x0000000141E10448

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x000000014129E920
bool sub_000000014129E920(Message14129E920* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage14129E920* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E10448->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage14129E920* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E10448->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(2))
    {
        IMessage14129E920* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E10448->pThird;
        if (!pThird->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
