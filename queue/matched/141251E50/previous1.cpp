struct IDeletable_00000001412507B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Deletable_00000001412507B0
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IDeletable_00000001412507B0* pField;
    IDeletable_00000001412507B0* pSecond;

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Deletable_00000001412507B0* g_0000000141E10130;   // 0x0000000141E10130

// Whether every sub-message that is present is initialized (falling back to the default instance's).
// 0x0000000141251E50
bool sub_0000000141251E50(Deletable_00000001412507B0* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IDeletable_00000001412507B0* pField = pMessage->pField ? pMessage->pField : g_0000000141E10130->pField;
        if (!pField->IsInitialized())
        {
            return false;
        }
    }
    if (pMessage->HasBit(1))
    {
        IDeletable_00000001412507B0* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E10130->pSecond;
        if (!pSecond->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
