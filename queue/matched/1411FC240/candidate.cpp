struct IMessage1411FC240
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message1411FC240
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411FC240* pFirst;
    IMessage1411FC240* pSecond;
    IMessage1411FC240* pThird;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message1411FC240* g_0000000141E0FDD0;   // 0x0000000141E0FDD0
// iblis: differs the default instance is read here through a view of its three sub-message fields

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411FC240
bool sub_00000001411FC240(Message1411FC240* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411FC240* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FDD0->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411FC240* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FDD0->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(2))
    {
        IMessage1411FC240* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E0FDD0->pThird;
        if (!pThird->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
