// Protobuf IsInitialized(): the required sub-message (or the default instance's) must be set and initialized, and so
// must every repeated element and the optional last sub-message.
struct IMessage_1412201A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message_1412201A0
{
    void* pVTable;
    void* pMetadata;
    unsigned int nHasBits;
    char _unk0x14[0x4];
    IMessage_1412201A0* pFirst;                     // 0x18
    IMessage_1412201A0** pElements;                 // 0x20
    int nElements;                          // 0x28
    char _unk0x2C[0x38 - 0x2C];
    IMessage_1412201A0* pOther;                   // 0x38

    bool HasBit(int nBit) const
    {
        return ((nHasBits >> nBit) & 1) != 0;
    }
};
struct Message;
extern Message* QueryRequest_default_instance_;   // 0x0000000141E0FF60

// 0x00000001412201A0
bool sub_00000001412201A0(Message_1412201A0* pMessage)
{
    if ((pMessage->nHasBits & 1) != 1)
        return false;
    if (pMessage->HasBit(0))
    {
        IMessage_1412201A0* pFirst = pMessage->pFirst ? pMessage->pFirst : reinterpret_cast<Message_1412201A0*>(QueryRequest_default_instance_)->pFirst;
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
        IMessage_1412201A0* pOther = pMessage->pOther ? pMessage->pOther : reinterpret_cast<Message_1412201A0*>(QueryRequest_default_instance_)->pOther;
        if (!pOther->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
