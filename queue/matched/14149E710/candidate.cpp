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

struct Child58_14149E710
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    char a38[8];                         // 0x38
};

struct Message_141488450
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
};

struct Message_14149E710
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    Message_141488450* p38;              // 0x38
    ProtoString_14132B2C0* p40;          // 0x40
    ProtoString_14132B2C0* p48;          // 0x48
    ProtoString_14132B2C0* p50;          // 0x50
    Child58_14149E710* p58;              // 0x58
};

void sub_0000000141488450(Message_141488450* pThis);   // 0x0000000141488450

// Clear of a protobuf lite message: its set fields, its repeated fields, the has-bits and the unknown fields.
// 0x000000014149E710
void sub_000000014149E710(Message_14149E710* pThis)
{
    if (pThis->nHasBits & 0x1F)
    {
        if (HasBit(pThis->nHasBits, 0))
        {
            if (pThis->p38)
                sub_0000000141488450(pThis->p38);
        }
        if (HasBit(pThis->nHasBits, 1))
        {
            if (pThis->p40 != g_0000000141CFBD30)
                pThis->p40->Clear();
        }
        if (HasBit(pThis->nHasBits, 2))
        {
            if (pThis->p48 != g_0000000141CFBD30)
                pThis->p48->Clear();
        }
        if (HasBit(pThis->nHasBits, 3))
        {
            if (pThis->p50 != g_0000000141CFBD30)
                pThis->p50->Clear();
        }
        if (HasBit(pThis->nHasBits, 4))
        {
            if (Child58_14149E710* p58 = pThis->p58)
            {
                memset(&p58->a38, 0, 8);
                memset(&p58->nHasBits, 0, 4);
                p58->tUnknown.Clear();
            }
        }
    }
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
