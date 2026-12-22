// Protobuf IsInitialized(): the optional sub-message (or the default instance's) and every repeated element
// must be initialized.
struct IMessage141195680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message141195680
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage141195680* pFirst;                     // 0x18
    IMessage141195680** pElements;                 // 0x20
    int nElements;                          // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message141195680* g_0000000141E0F950;   // 0x0000000141E0F950

// 0x0000000141195680
bool sub_0000000141195680(Message141195680* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage141195680* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0F950->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    for (int i = pMessage->nElements; --i >= 0;)
    {
        if (!pMessage->pElements[i]->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
