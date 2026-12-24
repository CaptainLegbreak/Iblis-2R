extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

// file-local: the link knew that no pointer reaches it
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

__forceinline bool HasBit(unsigned int nBits, int nBit)
{
    return (unsigned char)(nBits >> nBit) & 1;
}

struct RepeatedString_ProtoMerge
{
    ProtoString_14132B2C0** ppItems;             // 0x00
    int nCount;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppItems[i]->Clear();
        nCount = 0;
    }
};

struct MessageLite_ProtoMerge
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Clear();
};

struct RepeatedMessage_ProtoMerge
{
    MessageLite_ProtoMerge** ppItems;             // 0x00
    int nCount;                             // 0x08
    int nAllocated;                         // 0x0C
    int nTotal;                             // 0x10

    void Clear()
    {
        for (int i = 0; i < nCount; i++)
            ppItems[i]->Clear();
        nCount = 0;
    }
};

struct Child70_14133D650
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char a38[16];                        // 0x38
};

struct Message_14133D650
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    RepeatedString_ProtoMerge t38;       // 0x38
    ProtoString_14132B2C0* p50;          // 0x50
    char a58[24];                        // 0x58
    Child70_14133D650* p70;              // 0x70
    ProtoString_14132B2C0* p78;          // 0x78
    char a80[8];                         // 0x80
    RepeatedMessage_ProtoMerge t88;      // 0x88
    RepeatedMessage_ProtoMerge tA0;      // 0xA0
    ProtoString_14132B2C0* pB8;          // 0xB8
    int nC0;                             // 0xC0
};


// Clear of a protobuf lite message: its set fields, its repeated fields, the has-bits and the unknown fields.
// 0x000000014133D650
void sub_000000014133D650(Message_14133D650* pThis)
{
    ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
    if (pThis->nHasBits & 0xFE)
    {
        memset(&pThis->a58, 0, 24);
        if (HasBit(pThis->nHasBits, 1))
        {
            if (pThis->p50 != pEmpty)
                pThis->p50->Clear();
        }
        if (HasBit(pThis->nHasBits, 5))
        {
            if (Child70_14133D650* p70 = pThis->p70)
            {
                memset(&p70->a38, 0, 16);
                memset(&p70->nHasBits, 0, 4);
                p70->tUnknown.Clear();
            }
        }
        if (HasBit(pThis->nHasBits, 7))
        {
            if (pThis->p78 != pEmpty)
                pThis->p78->Clear();
        }
    }
    if (pThis->nHasBits & 0x3300)
    {
        memset(&pThis->a80, 0, 8);
        if (HasBit(pThis->nHasBits, 12))
        {
            if (pThis->pB8 != pEmpty)
                pThis->pB8->Clear();
        }
        pThis->nC0 = 0;
    }
    pThis->t38.Clear();
    pThis->t88.Clear();
    pThis->tA0.Clear();
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
