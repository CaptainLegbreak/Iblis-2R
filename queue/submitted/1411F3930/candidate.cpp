struct IMessage1411F3930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message1411F3930
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411F3930* pFirst;
    IMessage1411F3930* pSecond;
    IMessage1411F3930* pThird;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message1411F3930* g_0000000141E0FCC8;   // 0x0000000141E0FCC8
// iblis: differs the default instance is read here through its message type, not as an untyped pointer

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411F3930
bool sub_00000001411F3930(Message1411F3930* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411F3930* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FCC8->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411F3930* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FCC8->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(2))
    {
        IMessage1411F3930* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E0FCC8->pThird;
        if (!pThird->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
