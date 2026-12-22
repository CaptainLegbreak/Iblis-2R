extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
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
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

__forceinline bool HasBit(unsigned int nBits, int nBit)
{
    return (unsigned char)(nBits >> nBit) & 1;
}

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

struct Message_1415223D0
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;          // 0x38
    ProtoString_1413B9650* p40;          // 0x40
    unsigned long long n48;              // 0x48
    ProtoString_1413B9650* p50;          // 0x50
    ProtoString_1413B9650* p58;          // 0x58
    char a60[8];                         // 0x60
    ProtoString_1413B9650* p68;          // 0x68
    ProtoString_1413B9650* p70;          // 0x70
    RepeatedMessage_ProtoMerge t78;      // 0x78
    ProtoString_1413B9650* p90;          // 0x90
};


// Clear of a protobuf lite message: its set fields, its repeated fields, the has-bits and the unknown fields.
// 0x00000001415223D0
void sub_00000001415223D0(Message_1415223D0* pThis)
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    if (pThis->nHasBits & 0xFF)
    {
        memset(&pThis->a60, 0, 8);
        if (HasBit(pThis->nHasBits, 0))
        {
            if (pThis->p38 != pEmpty)
                pThis->p38->Clear();
        }
        if (HasBit(pThis->nHasBits, 1))
        {
            if (pThis->p40 != pEmpty)
                pThis->p40->Clear();
        }
        pThis->n48 = 0;
        if (HasBit(pThis->nHasBits, 4))
        {
            if (pThis->p50 != pEmpty)
                pThis->p50->Clear();
        }
        if (HasBit(pThis->nHasBits, 5))
        {
            if (pThis->p58 != pEmpty)
                pThis->p58->Clear();
        }
        if (HasBit(pThis->nHasBits, 6))
        {
            if (pThis->p68 != pEmpty)
                pThis->p68->Clear();
        }
    }
    if (pThis->nHasBits & 0x500)
    {
        if (HasBit(pThis->nHasBits, 8))
        {
            if (pThis->p70 != pEmpty)
                pThis->p70->Clear();
        }
        if (HasBit(pThis->nHasBits, 10))
        {
            if (pThis->p90 != pEmpty)
                pThis->p90->Clear();
        }
    }
    pThis->t78.Clear();
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
