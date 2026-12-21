struct IMessage141266630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

// A repeated message field: its elements and their count.
struct RepeatedPtr_141266630
{
    IMessage141266630** ppElements;         // 0x00
    int nSize;                              // 0x08
    char pad0C[0x1C];
};

// protobuf's AllAreInitialized: every element, last first.
__forceinline bool AllAreInitialized_141266630(const RepeatedPtr_141266630& tField)
{
    for (int i = tField.nSize; --i >= 0;)
    {
        if (!tField.ppElements[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Deletable_0000000141262E60
{
    void* pVTable;                          // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    char _unk0x14[0x4];
    IMessage141266630* pFirst;              // 0x18
    IMessage141266630* pSecond;             // 0x20
    RepeatedPtr_141266630 tThird;           // 0x28

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Deletable_0000000141262E60* g_0000000141E10200;   // 0x0000000141E10200

// Whether both set sub-messages (or the default instance's) and every element of the repeated field are initialized.
// 0x0000000141266630
bool sub_0000000141266630(Deletable_0000000141262E60* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage141266630* pFirst = pMessage->pFirst ? pMessage->pFirst : g_0000000141E10200->pFirst;
        if (!pFirst->IsInitialized())
            return false;
    }
    if (pMessage->HasBit(1))
    {
        IMessage141266630* pSecond = pMessage->pSecond ? pMessage->pSecond : g_0000000141E10200->pSecond;
        if (!pSecond->IsInitialized())
            return false;
    }
    if (!AllAreInitialized_141266630(pMessage->tThird))
        return false;
    return true;
}
