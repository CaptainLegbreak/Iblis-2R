struct IMessage14125B9F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message14125B9F0
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage14125B9F0* pFirst;
    IMessage14125B9F0* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message14125B9F0* g_0000000141E101B8;   // 0x0000000141E101B8

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x000000014125B9F0
bool sub_000000014125B9F0(Message14125B9F0* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage14125B9F0* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E101B8->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage14125B9F0* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E101B8->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
