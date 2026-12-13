// Writes the message's one sub-message field when it is set, then any unknown fields it carries.
struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message
{
    void* pVtbl;
    void* p8;
    unsigned char nHasBits;
    IMessage* pOptions;
};
struct Node_1411BCD50
{
    void* p0;
    void* p8;
};

struct Metadata_1411BCD50
{
    Node_1411BCD50* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

extern Message* g_0000000141E0FB28;   // 0x0000000141E0FB28

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0

// 0x00000001411BCD50
unsigned char* sub_00000001411BCD50(Message* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        IMessage* pMessage = pThis->pOptions ? pThis->pOptions : g_0000000141E0FB28->pOptions;
        pOut = sub_000000014118E0E0(1, pMessage, pOut);
    }
    Metadata_1411BCD50* pMetadata = reinterpret_cast<Metadata_1411BCD50*>(&pThis->p8);
    if (pMetadata->pNode && pMetadata->pNode->p8)
        pOut = pMetadata->Get(pOut);
    return pOut;
}
