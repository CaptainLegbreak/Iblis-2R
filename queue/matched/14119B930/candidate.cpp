// Protobuf IsInitialized(): the required sub-message (or the default instance's) must be set and initialized, and so
// must every repeated element and the optional last sub-message.
struct IMessage_14119B930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message_14119B930
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage_14119B930* pFirst;                     // 0x18
    IMessage_14119B930** pElements;                 // 0x20
    int nElements;                          // 0x28
    char _unk0x2C[0x38 - 0x2C];
    IMessage_14119B930* pOther;                   // 0x38

    bool HasBit(int nBit) const
    {
        return ((nHasBits >> nBit) & 1) != 0;
    }
};
struct Message;
extern Message* QueryRequest_default_instance_;   // 0x0000000141D20D58

// 0x000000014119B930
bool sub_000000014119B930(Message_14119B930* pMessage)
{
    if ((pMessage->nHasBits & 1) != 1)
        return false;
    if (pMessage->HasBit(0))
    {
        IMessage_14119B930* pFirst = pMessage->pFirst ? pMessage->pFirst : reinterpret_cast<Message_14119B930*>(QueryRequest_default_instance_)->pFirst;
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
    if (pMessage->HasBit(2))
    {
        IMessage_14119B930* pOther = pMessage->pOther ? pMessage->pOther : reinterpret_cast<Message_14119B930*>(QueryRequest_default_instance_)->pOther;
        if (!pOther->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
