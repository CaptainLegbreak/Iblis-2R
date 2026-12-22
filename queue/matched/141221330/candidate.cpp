struct IMessage141221330
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

// A repeated message field: its elements and their count.
struct RepeatedPtr_141221330
{
    IMessage141221330** ppElements;         // 0x00
    int nSize;                              // 0x08
    char pad0C[0x1C];
};

// protobuf's AllAreInitialized: every element, last first.
__forceinline bool AllAreInitialized_141221330(const RepeatedPtr_141221330& tField)
{
    for (int i = tField.nSize; --i >= 0;)
    {
        if (!tField.ppElements[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Message141221330
{
    void* pVTable;                          // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    char _unk0x14[0x4];
    IMessage141221330* pFirst;              // 0x18
    RepeatedPtr_141221330 tSecond;          // 0x20
    RepeatedPtr_141221330 tThird;           // 0x48

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
extern Message141221330* BatchSubscribeRequest_default_instance_;   // 0x0000000141E0FF50

// Whether the set sub-message (or the default instance's) and every element of both repeated fields are initialized.
// 0x0000000141221330
bool sub_0000000141221330(Message141221330* pMessage)
{
    if (pMessage->HasBit(0))
    {
        IMessage141221330* pFirst = pMessage->pFirst ? pMessage->pFirst : BatchSubscribeRequest_default_instance_->pFirst;
        if (!pFirst->IsInitialized())
            return false;
    }
    if (!AllAreInitialized_141221330(pMessage->tSecond))
        return false;
    if (!AllAreInitialized_141221330(pMessage->tThird))
        return false;
    return true;
}
