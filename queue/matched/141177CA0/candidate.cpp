struct IMessage141177CA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message141177CA0
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage141177CA0* pFirst;
    IMessage141177CA0* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message141177CA0* g_0000000141E0F938;   // 0x0000000141E0F938

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x0000000141177CA0
bool sub_0000000141177CA0(Message141177CA0* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage141177CA0* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0F938->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage141177CA0* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0F938->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
