struct IDeletable_00000001411FEE30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Deletable_00000001411FEE30
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IDeletable_00000001411FEE30* pFirst;
    IDeletable_00000001411FEE30* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Deletable_00000001411FEE30* g_0000000141E0FE20;   // 0x0000000141E0FE20

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x0000000141200EE0
bool sub_0000000141200EE0(Deletable_00000001411FEE30* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IDeletable_00000001411FEE30* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E0FE20->pFirst;
        if (!pFirst->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IDeletable_00000001411FEE30* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E0FE20->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
