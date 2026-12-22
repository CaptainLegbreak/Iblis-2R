// Protobuf IsInitialized(): the required sub-message (or the default instance's) must be set and initialized, and so
// must every repeated element.
struct IMessage_14129B190
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message_14129B190
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage_14129B190* pFirst;                     // 0x18
    IMessage_14129B190** pElements;                 // 0x20
    int nElements;                          // 0x28

    bool HasBit(int nBit) const
    {
        return ((nHasBits >> nBit) & 1) != 0;
    }
};
extern void* default_instance_;   // 0x0000000141E10440

// 0x000000014129B190
bool sub_000000014129B190(Message_14129B190* pMessage)
{
    if ((pMessage->nHasBits & 1) != 1)
        return false;
    if (pMessage->HasBit(0))
    {
        IMessage_14129B190* pFirst = pMessage->pFirst ? pMessage->pFirst : static_cast<Message_14129B190*>(default_instance_)->pFirst;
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
