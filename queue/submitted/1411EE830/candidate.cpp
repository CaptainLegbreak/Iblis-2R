struct IMessage1411EE830
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message1411EE830
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411EE830* pFirst;
    IMessage1411EE830* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message1411EE830* g_0000000141E0FD18;   // 0x0000000141E0FD18

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411EE830
bool sub_00000001411EE830(Message1411EE830* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411EE830* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FD18->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411EE830* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FD18->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
