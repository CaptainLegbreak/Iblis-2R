struct IMessage
{
    virtual void Slot0();
};
struct Node_141275020
{
    void* p0;
    void* p8;
};
struct Metadata_141275020
{
    Node_141275020* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_0000000141228220(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x0000000141228220

// Message with one repeated sub-message field (1).
struct Message_141275020
{
    void* pVtbl;                        // 0x00
    Metadata_141275020 tMetadata;       // 0x08
    char unk0x10[0x08];
    IMessage** ppElements;              // 0x18
    int nCount;                         // 0x20
};

// Writes every element of field 1, then any unknown fields.
// 0x0000000141275020
unsigned char* sub_0000000141275020(Message_141275020* pThis, unsigned char* pTarget)
{
    for (int i = 0; i < pThis->nCount; ++i)
        pTarget = sub_0000000141228220(1, pThis->ppElements[i], pTarget);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pTarget = pThis->tMetadata.Get(pTarget);
    return pTarget;
}
