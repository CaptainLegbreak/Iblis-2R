// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Sub_1411841A0;
struct Node_1412163B0
{
    void* p0;
    void* p8;
};

struct Metadata_1412163B0
{
    Node_1412163B0* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct Message_1412163B0
{
    void* pVtbl;                    // 0x00
    Metadata_1412163B0 tMetadata;   // 0x08
    unsigned char nHasBits;         // 0x10
    Sub_1411841A0* pSub;                 // 0x18
};

extern Message_1412163B0* g_0000000141E0FE88;   // 0x0000000141E0FE88
// iblis: differs this is the message's default instance; the field reads need its type

unsigned char* sub_00000001411905F0(int nField, Sub_1411841A0* pMessage, unsigned char* pTarget);   // 0x00000001411905F0

// 0x00000001412163B0
unsigned char* sub_00000001412163B0(Message_1412163B0* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        Sub_1411841A0* pMessage = pThis->pSub ? pThis->pSub : g_0000000141E0FE88->pSub;
        pOut = sub_00000001411905F0(1, pMessage, pOut);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
