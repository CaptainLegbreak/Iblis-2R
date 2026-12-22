// Protobuf IsInitialized(): the required sub-message (or the default instance's) must be set and initialized, and so
// must every repeated element and the optional last sub-message.
struct IMessage_14121F890
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message_14121F890
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage_14121F890* pFirst;                     // 0x18
    IMessage_14121F890** pElements;                 // 0x20
    int nElements;                          // 0x28
    char _unk0x2C[0x38 - 0x2C];
    IMessage_14121F890* pOther;                   // 0x38

    bool HasBit(int nBit) const
    {
        return ((nHasBits >> nBit) & 1) != 0;
    }
};
extern void* default_instance_;   // 0x0000000141E0FF58

// 0x000000014121F890
bool sub_000000014121F890(Message_14121F890* pMessage)
{
    if ((pMessage->nHasBits & 1) != 1)
        return false;
    if (pMessage->HasBit(0))
    {
        IMessage_14121F890* pFirst = pMessage->pFirst ? pMessage->pFirst : static_cast<Message_14121F890*>(default_instance_)->pFirst;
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
    if (pMessage->HasBit(3))
    {
        IMessage_14121F890* pOther = pMessage->pOther ? pMessage->pOther : static_cast<Message_14121F890*>(default_instance_)->pOther;
        if (!pOther->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
