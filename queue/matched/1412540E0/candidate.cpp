struct IDeletable_0000000141252C90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Deletable_0000000141252C90
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IDeletable_0000000141252C90* pFirst;
    IDeletable_0000000141252C90* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Deletable_0000000141252C90* g_0000000141E10150;   // 0x0000000141E10150

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x00000001412540E0
bool sub_00000001412540E0(Deletable_0000000141252C90* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IDeletable_0000000141252C90* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E10150->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IDeletable_0000000141252C90* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E10150->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
