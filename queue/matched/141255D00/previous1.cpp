struct IMessage141255D00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

// A repeated message field: its elements and their count.
struct RepeatedPtr_141255D00
{
    IMessage141255D00** ppElements;         // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10
};

// protobuf's AllAreInitialized: every element, last first.
__forceinline bool AllAreInitialized_141255D00(const RepeatedPtr_141255D00& tField)
{
    for (int i = tField.nSize; --i >= 0;)
    {
        if (!tField.ppElements[i]->IsInitialized())
            return false;
    }
    return true;
}

struct Deletable_0000000141252C90
{
    void* pVTable;                          // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    IMessage141255D00* pFirst;             // 0x18
    IMessage141255D00* pSecond;             // 0x20
    unsigned long long q28;                 // 0x28
    RepeatedPtr_141255D00 tField3;          // 0x30
    IMessage141255D00* pField4;             // 0x48
    IMessage141255D00* pField5;             // 0x50
    unsigned long long q58;                 // 0x58
    unsigned long long q60;                 // 0x60
    IMessage141255D00* pField8;             // 0x68

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};
struct Instance_141255D00
{
    static Deletable_0000000141252C90* default_instance_;   // 0x0000000141E10148
};

// Whether the required fields are set and every sub-message (or the default instance's) is initialized.
// 0x0000000141255D00
bool sub_0000000141255D00(Deletable_0000000141252C90* pMessage)
{
    if ((pMessage->nHasBits & 0x00000006) != 0x00000006)
        return false;
    if (pMessage->HasBit(0))
    {
        IMessage141255D00* p = pMessage->pFirst ? pMessage->pFirst : Instance_141255D00::default_instance_->pFirst;
        if (!p->IsInitialized())
            return false;
    }
    if (pMessage->HasBit(1))
    {
        IMessage141255D00* p = pMessage->pSecond ? pMessage->pSecond : Instance_141255D00::default_instance_->pSecond;
        if (!p->IsInitialized())
            return false;
    }
    if (!AllAreInitialized_141255D00(pMessage->tField3))
        return false;
    if (pMessage->HasBit(4))
    {
        IMessage141255D00* p = pMessage->pField4 ? pMessage->pField4 : Instance_141255D00::default_instance_->pField4;
        if (!p->IsInitialized())
            return false;
    }
    if (pMessage->HasBit(5))
    {
        IMessage141255D00* p = pMessage->pField5 ? pMessage->pField5 : Instance_141255D00::default_instance_->pField5;
        if (!p->IsInitialized())
            return false;
    }
    if (pMessage->HasBit(8))
    {
        IMessage141255D00* p = pMessage->pField8 ? pMessage->pField8 : Instance_141255D00::default_instance_->pField8;
        if (!p->IsInitialized())
            return false;
    }
    return true;
}
