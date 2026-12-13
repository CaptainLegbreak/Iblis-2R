struct IMessage14129E0B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message14129E0B0
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage14129E0B0* pFirst;
    IMessage14129E0B0* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message14129E0B0* g_0000000141E10400;   // 0x0000000141E10400

// Whether both required sub-messages are present and every sub-message that is present is initialized (falling back to the default instance's).
// 0x000000014129E0B0
bool sub_000000014129E0B0(Message14129E0B0* pMessage)
{
    if ((pMessage->nHasBits & 3) != 3)
    {
        return false;
    }
    if (pMessage->HasBit(0))
    {
        IMessage14129E0B0* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E10400->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage14129E0B0* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E10400->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
