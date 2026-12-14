struct IMessage1411AB810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message1411AB810
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411AB810* pFirst;
    IMessage1411AB810* pSecond;
    IMessage1411AB810* pThird;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message1411AB810* g_0000000141E0FA18;   // 0x0000000141E0FA18

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411AB810
bool sub_00000001411AB810(Message1411AB810* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411AB810* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FA18->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411AB810* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FA18->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(2))
    {
        IMessage1411AB810* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E0FA18->pThird;
        if (!pThird->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
