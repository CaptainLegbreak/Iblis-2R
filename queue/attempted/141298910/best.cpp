struct IMessage
{
    virtual void Slot0();
};
struct Node_141298910
{
    void* p0;
    void* p8;
};
struct Metadata_141298910
{
    Node_141298910* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};
struct Extensions_141298910
{
    unsigned char* Write(int nStart, int nEnd, unsigned char* pTarget);   // 0x0000000140AB2E30
};

unsigned char* sub_0000000141199A20(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x0000000141199A20

// Message with one repeated sub-message field (1) and extensions 100 to 9999.
struct Message_141298910
{
    void* pVtbl;                        // 0x00
    Extensions_141298910 tExtensions;   // 0x08
    char unk0x09[0x27];
    Metadata_141298910 tMetadata;       // 0x30
    char unk0x38[0x08];
    IMessage** ppElements;              // 0x40
    int nCount;                         // 0x48
};

// Writes every element of field 1, then the extensions, then any unknown fields.
// 0x0000000141298910
unsigned char* sub_0000000141298910(Message_141298910* pThis, unsigned char* pTarget)
{
    for (int i = 0, n = pThis->nCount; i < n; ++i)
        pTarget = sub_0000000141199A20(1, pThis->ppElements[i], pTarget);
    pTarget = pThis->tExtensions.Write(100, 10000, pTarget);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pTarget = pThis->tMetadata.Get(pTarget);
    return pTarget;
}
