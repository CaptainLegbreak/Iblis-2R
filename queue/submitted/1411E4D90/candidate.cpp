struct IMessage1411E4D90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message1411E4D90
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage1411E4D90* pFirst;
    IMessage1411E4D90* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message1411E4D90* g_0000000141E0FD48;   // 0x0000000141E0FD48

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001411E4D90
bool sub_00000001411E4D90(Message1411E4D90* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage1411E4D90* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FD48->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage1411E4D90* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FD48->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
