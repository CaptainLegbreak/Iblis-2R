// Computes the serialized size of the message with two optional sub-messages, caching it.
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Node_1411E1D40
{
    void* p0;
    void* p8;
};

struct Metadata_1411E1D40
{
    Node_1411E1D40* pNode;
    int Size();   // 0x0000000140A6CFB0
};

struct Message
{
    void* pVtbl;                            // 0x00
    Metadata_1411E1D40 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
};

extern Message* DissolveChannelRequest_default_instance_;   // 0x0000000141E0FD68
// iblis: differs this is the message's default instance; the field reads need its type

int MessageSize_14118E1C0(void* pMessage);   // 0x000000014118E1C0
int sub_00000001411ADC60(void* pMessage);   // 0x00000001411ADC60

// 0x00000001411E1DD0
int sub_00000001411E1DD0(Message* pThis)
{
    int nTotal = 0;
    if (pThis->nHasBits & 0xFF)
    {
        Message* pDefault = DissolveChannelRequest_default_instance_;
        if (pThis->nHasBits & 1)
        {
            IMessage* pMessage = pThis->pFirst ? pThis->pFirst : pDefault->pFirst;
            nTotal = MessageSize_14118E1C0(pMessage) + 1;
        }
        if ((unsigned char)(pThis->nHasBits >> 1) & 1)
        {
            IMessage* pMessage = pThis->pSecond ? pThis->pSecond : pDefault->pSecond;
            nTotal += sub_00000001411ADC60(pMessage) + 1;
        }
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        nTotal += pThis->tMetadata.Size();
    pThis->nCachedSize = nTotal;
    return nTotal;
}
