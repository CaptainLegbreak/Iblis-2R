// Writes the sub-message field (1) and the bool field (2) when set, then any unknown fields.
struct IMessage
{
    virtual void Slot0();
};
struct Message
{
    void* pVtbl;                        // 0x00
    void* p8;                           // 0x08
    unsigned int nHasBits;              // 0x10
    char unk0x14[0x04];
    IMessage* pOptions;                 // 0x18
    bool bFlag;                         // 0x20
};
struct Node_1411BC000
{
    void* p0;
    void* p8;
};
struct Metadata_1411BC000
{
    Node_1411BC000* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};
extern Message* g_0000000141E0FB18;   // 0x0000000141E0FB18
unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_000000014071CC80(int nField, bool bValue, unsigned char* pTarget);   // 0x000000014071CC80

// 0x00000001411BC000
unsigned char* sub_00000001411BC000(Message* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nHasBits & 1)
    {
        IMessage* pMessage = pThis->pOptions;
        if (!pMessage)
            pMessage = g_0000000141E0FB18->pOptions;
        pOut = sub_000000014118E0E0(1, pMessage, pOut);
    }
    if (static_cast<bool>((pThis->nHasBits >> 1) & 1))
        pOut = sub_000000014071CC80(2, pThis->bFlag, pOut);
    Metadata_1411BC000* pMetadata = reinterpret_cast<Metadata_1411BC000*>(&pThis->p8);
    if (pMetadata->pNode && pMetadata->pNode->p8)
        pOut = pMetadata->Get(pOut);
    return pOut;
}
