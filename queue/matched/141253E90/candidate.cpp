// Writes the message's two sub-message fields when they are set, then any unknown fields it carries.
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Node_141253E90
{
    void* p0;
    void* p8;
};

struct Metadata_141253E90
{
    Node_141253E90* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_141253E90
{
    void* pVtbl;                            // 0x00
    Metadata_141253E90 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
};

extern Message_141253E90* g_0000000141E10150;   // 0x0000000141E10150
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_000000014118E480(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E480
unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0

// 0x0000000141253E90
unsigned char* sub_0000000141253E90(Message_141253E90* pThis, unsigned char* pTarget)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        IMessage* pMessage = pThis->pFirst ? pThis->pFirst : g_0000000141E10150->pFirst;
        pTarget = sub_000000014118E480(1, pMessage, pTarget);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        IMessage* pMessage = pThis->pSecond ? pThis->pSecond : g_0000000141E10150->pSecond;
        pTarget = sub_000000014118E0E0(2, pMessage, pTarget);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        return pThis->tMetadata.Get(pTarget);
    return pTarget;
}
