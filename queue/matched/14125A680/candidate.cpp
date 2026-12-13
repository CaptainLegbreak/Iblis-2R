struct IMessage14125A680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message14125A680
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage14125A680* pFirst;
    IMessage14125A680* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message14125A680* g_0000000141E10170;   // 0x0000000141E10170

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x000000014125A680
bool sub_000000014125A680(Message14125A680* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage14125A680* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E10170->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IMessage14125A680* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E10170->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
