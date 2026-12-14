// Writes the message's two sub-message fields when they are set, then any unknown fields it carries.
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Node_14118D900
{
    void* p0;
    void* p8;
};

struct Metadata_14118D900
{
    Node_14118D900* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_14118D900
{
    void* pVtbl;                            // 0x00
    Metadata_14118D900 tMetadata;           // 0x08
    unsigned int nHasBits;                  // 0x10
    IMessage* pFirst;                       // 0x18
    IMessage* pSecond;                      // 0x20
};

extern Message_14118D900* g_0000000141E0F8F8;   // 0x0000000141E0F8F8
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_0000000141191740(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x0000000141191740

// 0x000000014118D900
unsigned char* sub_000000014118D900(Message_14118D900* pThis, unsigned char* pTarget)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        IMessage* pMessage = pThis->pFirst ? pThis->pFirst : g_0000000141E0F8F8->pFirst;
        pTarget = sub_0000000141191740(2, pMessage, pTarget);
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        IMessage* pMessage = pThis->pSecond ? pThis->pSecond : g_0000000141E0F8F8->pSecond;
        pTarget = sub_0000000141191740(3, pMessage, pTarget);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        return pThis->tMetadata.Get(pTarget);
    return pTarget;
}
