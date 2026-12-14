struct IMessage
{
    virtual void Slot0();
};

struct Node_14118A200
{
    void* p0;
    void* p8;
};
struct Metadata_14118A200
{
    Node_14118A200* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

unsigned char* sub_000000014118E0E0(int nField, IMessage* pMessage, unsigned char* pTarget);   // 0x000000014118E0E0
unsigned char* sub_0000000140A6C720(int nField, int nValue, unsigned char* pTarget);   // 0x0000000140A6C720
unsigned char* sub_0000000140713C40(int nField, unsigned long long nValue, unsigned char* pTarget);   // 0x0000000140713C40

// Message with a three-way oneof at +0x18 (case at +0x20).
struct Message_14118A200
{
    void* pVtbl;                        // 0x00
    Metadata_14118A200 tMetadata;       // 0x08
    char unk0x10[0x08];
    union
    {
        IMessage* pMessage;
        int nValue;
        unsigned long long nWide;
    } uValue;                           // 0x18
    volatile int nCase;                 // 0x20
};

// Writes whichever oneof field is set, then any unknown fields.
// 0x000000014118A200
unsigned char* sub_000000014118A200(Message_14118A200* pThis, unsigned char* pTarget)
{
    unsigned char* pOut = pTarget;
    if (pThis->nCase == 1)
        pOut = sub_000000014118E0E0(1, pThis->uValue.pMessage, pOut);
    if (pThis->nCase == 2)
        pOut = sub_0000000140A6C720(2, pThis->uValue.nValue, pOut);
    if (pThis->nCase == 3)
        pOut = sub_0000000140713C40(3, pThis->uValue.nWide, pOut);
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        pOut = pThis->tMetadata.Get(pOut);
    return pOut;
}
