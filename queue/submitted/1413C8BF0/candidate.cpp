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

struct Child40_58_1413C8BF0
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char a38[32];                        // 0x38
};

struct Child40_1413C8BF0
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;          // 0x38
    char a40[8];                         // 0x40
    ProtoString_1413B9650* p48;          // 0x48
    char a50[8];                         // 0x50
    Child40_58_1413C8BF0* p58;           // 0x58
    int n60;                             // 0x60
};

struct Message_1413C8BF0
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;          // 0x38
    Child40_1413C8BF0* p40;              // 0x40
    ProtoString_1413B9650* p48;          // 0x48
    char a50[8];                         // 0x50
    ProtoString_1413B9650* p58;          // 0x58
    char a60[5];                         // 0x60
    char unk0x65[0x3];
    RepeatedString_ProtoMerge t68;       // 0x68
    ProtoString_1413B9650* p80;          // 0x80
    ProtoString_1413B9650* p88;          // 0x88
    ProtoString_1413B9650* p90;          // 0x90
    ProtoString_1413B9650* p98;          // 0x98
};


// Clear of a protobuf lite message: its set fields, its repeated fields, the has-bits and the unknown fields.
// 0x00000001413C8BF0
void sub_00000001413C8BF0(Message_1413C8BF0* pThis)
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    if (pThis->nHasBits & 0xFF)
    {
        memset(&pThis->a50, 0, 8);
        memset(&pThis->a60, 0, 5);
        if (HasBit(pThis->nHasBits, 0))
        {
            if (pThis->p38 != pEmpty)
                pThis->p38->Clear();
        }
        if (HasBit(pThis->nHasBits, 1))
        {
            if (Child40_1413C8BF0* p40 = pThis->p40)
            {
                if (p40->nHasBits & 0xFF)
                {
                    memset(&p40->a40, 0, 8);
                    memset(&p40->a50, 0, 8);
                    if (HasBit(p40->nHasBits, 0))
                    {
                        if (p40->p38 != pEmpty)
                            p40->p38->Clear();
                    }
                    if (HasBit(p40->nHasBits, 4))
                    {
                        if (p40->p48 != pEmpty)
                            p40->p48->Clear();
                    }
                    if (HasBit(p40->nHasBits, 5))
                    {
                        if (Child40_58_1413C8BF0* p40_58 = p40->p58)
                        {
                            memset(&p40_58->a38, 0, 32);
                            memset(&p40_58->nHasBits, 0, 4);
                            p40_58->tUnknown.Clear();
                        }
                    }
                    p40->n60 = 0;
                }
                memset(&p40->nHasBits, 0, 4);
                p40->tUnknown.Clear();
            }
        }
        if (HasBit(pThis->nHasBits, 3))
        {
            if (pThis->p48 != pEmpty)
                pThis->p48->Clear();
        }
        if (HasBit(pThis->nHasBits, 4))
        {
            if (pThis->p58 != pEmpty)
                pThis->p58->Clear();
        }
    }
    if (pThis->nHasBits & 0x1E00)
    {
        if (HasBit(pThis->nHasBits, 9))
        {
            if (pThis->p80 != pEmpty)
                pThis->p80->Clear();
        }
        if (HasBit(pThis->nHasBits, 10))
        {
            if (pThis->p88 != pEmpty)
                pThis->p88->Clear();
        }
        if (HasBit(pThis->nHasBits, 11))
        {
            if (pThis->p90 != pEmpty)
                pThis->p90->Clear();
        }
        if (HasBit(pThis->nHasBits, 12))
        {
            if (pThis->p98 != pEmpty)
                pThis->p98->Clear();
        }
    }
    pThis->t68.Clear();
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
