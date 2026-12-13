// Writes the message's one sub-message field (field 2) when it is set, then any unknown fields it carries.
struct Node_0000000141214930
{
    void* p0;
    void* p8;
};

struct Metadata_0000000141214930
{
    Node_0000000141214930* pNode;
    unsigned char* Get(unsigned char* pTarget);   // 0x0000000140A6CCA0
};

struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
    char pad08[0x14 - 0x08];
    int nCachedSize;                        // 0x14
};

struct Message
{
    void* pVtbl;
    Metadata_0000000141214930 tMetadata;    // 0x08
    unsigned char nHasBits;                 // 0x10
    IMessage* pOptions;                     // 0x18
};
extern Message* g_0000000141E0FF10;   // 0x0000000141E0FF10

unsigned char* sub_0000000140A6B9B0(unsigned int nValue, unsigned char* pTarget);   // 0x0000000140A6B9B0
unsigned char* sub_0000000141183A20(IMessage* pMessage, unsigned char* pTarget);   // 0x0000000141183A20

inline unsigned char* WriteVarint32_141214930(unsigned int nValue, unsigned char* pTarget)
{
    if (nValue < 0x80)
    {
        *pTarget = (unsigned char)nValue;
        return pTarget + 1;
    }
    return sub_0000000140A6B9B0(nValue, pTarget);
}

// 0x0000000141214930
unsigned char* sub_0000000141214930(Message* pThis, unsigned char* pTarget)
{
    if (pThis->nHasBits & 1)
    {
        IMessage* pOptions = pThis->pOptions ? pThis->pOptions : g_0000000141E0FF10->pOptions;
        *pTarget = 0x12;
        pTarget = WriteVarint32_141214930(pOptions->nCachedSize, pTarget + 1);
        pTarget = sub_0000000141183A20(pOptions, pTarget);
    }
    if (pThis->tMetadata.pNode && pThis->tMetadata.pNode->p8)
        return pThis->tMetadata.Get(pTarget);
    return pTarget;
}
