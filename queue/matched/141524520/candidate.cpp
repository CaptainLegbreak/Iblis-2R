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

struct RepeatedString_ProtoMerge
{
    ProtoString_1413B9650** ppItems;             // 0x00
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

struct Message_141524520
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;          // 0x38
    ProtoString_1413B9650* p40;          // 0x40
    ProtoString_1413B9650* p48;          // 0x48
    ProtoString_1413B9650* p50;          // 0x50
    unsigned long long n58;              // 0x58
    ProtoString_1413B9650* p60;          // 0x60
    RepeatedString_ProtoMerge t68;       // 0x68
    RepeatedString_ProtoMerge t80;       // 0x80
    ProtoString_1413B9650* p98;          // 0x98
    int nA0;                             // 0xA0
    int nA4;                             // 0xA4
    RepeatedString_ProtoMerge tA8;       // 0xA8
    RepeatedString_ProtoMerge tC0;       // 0xC0
    RepeatedString_ProtoMerge tD8;       // 0xD8
    ProtoString_1413B9650* pF0;          // 0xF0
    ProtoString_1413B9650* pF8;          // 0xF8
    RepeatedString_ProtoMerge t100;      // 0x100
};


// Clear of a protobuf lite message: its set fields, its repeated fields, the has-bits and the unknown fields.
// 0x0000000141524520
void sub_0000000141524520(Message_141524520* pThis)
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    if (pThis->nHasBits & 0x7F)
    {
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
        if (HasBit(pThis->nHasBits, 2))
        {
            if (pThis->p48 != pEmpty)
                pThis->p48->Clear();
        }
        if (HasBit(pThis->nHasBits, 3))
        {
            if (pThis->p50 != pEmpty)
                pThis->p50->Clear();
        }
        pThis->n58 = 0;
        pThis->nA0 = 0;
        if (HasBit(pThis->nHasBits, 6))
        {
            if (pThis->p60 != pEmpty)
                pThis->p60->Clear();
        }
    }
    if (pThis->nHasBits & 0xE200)
    {
        if (HasBit(pThis->nHasBits, 9))
        {
            if (pThis->p98 != pEmpty)
                pThis->p98->Clear();
        }
        if (HasBit(pThis->nHasBits, 13))
        {
            if (pThis->pF0 != pEmpty)
                pThis->pF0->Clear();
        }
        pThis->nA4 = 0;
        if (HasBit(pThis->nHasBits, 15))
        {
            if (pThis->pF8 != pEmpty)
                pThis->pF8->Clear();
        }
    }
    pThis->t68.Clear();
    pThis->t80.Clear();
    pThis->tA8.Clear();
    pThis->tC0.Clear();
    pThis->tD8.Clear();
    pThis->t100.Clear();
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
