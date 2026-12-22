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

struct Child90_141528F90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char a38[16];                        // 0x38
};

struct ChildA0_141528F90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char a38[16];                        // 0x38
};

struct ChildA8_141528F90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char a38[16];                        // 0x38
};

struct ChildB0_141528F90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char a38[16];                        // 0x38
};

struct Message_141528F90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;          // 0x38
    ProtoString_1413B9650* p40;          // 0x40
    ProtoString_1413B9650* p48;          // 0x48
    char a50[32];                        // 0x50
    char a70[32];                        // 0x70
    Child90_141528F90* p90;              // 0x90
    char a98[8];                         // 0x98
    ChildA0_141528F90* pA0;              // 0xA0
    ChildA8_141528F90* pA8;              // 0xA8
    ChildB0_141528F90* pB0;              // 0xB0
};


// Clear of a protobuf lite message: its set fields, its repeated fields, the has-bits and the unknown fields.
// 0x0000000141528F90
void sub_0000000141528F90(Message_141528F90* pThis)
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    if (pThis->nHasBits & 0xFF)
    {
        memset(&pThis->a50, 0, 32);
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
    }
    if (pThis->nHasBits & 0xFF00)
    {
        memset(&pThis->a70, 0, 32);
    }
    if (pThis->nHasBits & 0x3F0000)
    {
        memset(&pThis->a98, 0, 8);
        if (HasBit(pThis->nHasBits, 16))
        {
            if (Child90_141528F90* p90 = pThis->p90)
            {
                memset(&p90->a38, 0, 16);
                memset(&p90->nHasBits, 0, 4);
                p90->tUnknown.Clear();
            }
        }
        if (HasBit(pThis->nHasBits, 19))
        {
            if (ChildA0_141528F90* pA0 = pThis->pA0)
            {
                memset(&pA0->a38, 0, 16);
                memset(&pA0->nHasBits, 0, 4);
                pA0->tUnknown.Clear();
            }
        }
        if (HasBit(pThis->nHasBits, 20))
        {
            if (ChildA8_141528F90* pA8 = pThis->pA8)
            {
                memset(&pA8->a38, 0, 16);
                memset(&pA8->nHasBits, 0, 4);
                pA8->tUnknown.Clear();
            }
        }
        if (HasBit(pThis->nHasBits, 21))
        {
            if (ChildB0_141528F90* pB0 = pThis->pB0)
            {
                memset(&pB0->a38, 0, 16);
                memset(&pB0->nHasBits, 0, 4);
                pB0->tUnknown.Clear();
            }
        }
    }
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
