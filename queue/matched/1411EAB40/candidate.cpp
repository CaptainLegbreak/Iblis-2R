struct IMessage1411EAB40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message_1411EA460
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411EAB40* pFirst;
    IMessage1411EAB40* pSecond;
    IMessage1411EAB40* pThird;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message_1411EA460* g_0000000141E0FD40;   // 0x0000000141E0FD40

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411EAB40
bool sub_00000001411EAB40(Message_1411EA460* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411EAB40* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FD40->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411EAB40* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FD40->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(2))
    {
        IMessage1411EAB40* pThird = pMessage->pThird ? pMessage->pThird : g_0000000141E0FD40->pThird;
        if (!pThird->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
