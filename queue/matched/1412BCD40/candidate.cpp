// Writes the message's two sub-message fields when they are set, then any unknown fields it carries.
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Node_1412BCD40
{
    void* p0;
    void* p8;
};

struct Metadata_1412BCD40
{
    Node_1412BCD40* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_1412BCD40
{
    void* pVtbl;                            // 0x00
    Metadata_1412BCD40 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
};

extern Message_1412BCD40* g_0000000141E10528;   // 0x0000000141E10528
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_00000001411AD100(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411AD100
// iblis: differs every sub-message writer is called with the common message interface here
unsigned char* sub_00000001411ADA60(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x00000001411ADA60

// 0x00000001412BCD40
unsigned char* sub_00000001412BCD40(Message_1412BCD40* pThis, unsigned char* pTarget)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        IMessage* pMessage = pThis->pFirst ? pThis->pFirst : g_0000000141E10528->pFirst;
        pTarget = sub_00000001411AD100(1, pMessage, pTarget);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        IMessage* pMessage = pThis->pSecond ? pThis->pSecond : g_0000000141E10528->pSecond;
        pTarget = sub_00000001411ADA60(2, pMessage, pTarget);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        return pThis->tMetadata.Get(pTarget);
    return pTarget;
}
