// Protobuf IsInitialized(): the optional sub-message (or the default instance's) and every repeated element
// must be initialized.
struct IMessage141195EF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message141195EF0
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage141195EF0* pFirst;                     // 0x18
    IMessage141195EF0** pElements;                 // 0x20
    int nElements;                          // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message141195EF0* g_0000000141E0F970;   // 0x0000000141E0F970

// 0x0000000141195EF0
bool sub_0000000141195EF0(Message141195EF0* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage141195EF0* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0F970->pFirst;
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
