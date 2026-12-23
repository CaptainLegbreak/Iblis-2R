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

struct Child98_141516A90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;          // 0x38
    ProtoString_1413B9650* p40;          // 0x40
};

struct Child58_141516A90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    ProtoString_1413B9650* p38;          // 0x38
    ProtoString_1413B9650* p40;          // 0x40
    ProtoString_1413B9650* p48;          // 0x48
};

struct Message_141514850
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
};

struct Object_141512240
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34

    void Clear();   // 0x0000000141512240
};

struct Message_141515C60
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
};

struct Message_141518680
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34

    void Clear();   // 0x0000000141518680
};

struct Message_141516A90
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 tUnknown;         // 0x08
    char unk0x18[0x18];
    unsigned int nHasBits;                  // 0x30
    int nCachedSize;                        // 0x34
    Message_141514850* p38;              // 0x38
    char a40[16];                        // 0x40
    Object_141512240* p50;              // 0x50
    Child58_141516A90* p58;              // 0x58
    ProtoString_1413B9650* p60;          // 0x60
    unsigned long long n68;              // 0x68
    unsigned long long n70;              // 0x70
    ProtoString_1413B9650* p78;          // 0x78
    Message_141515C60* p80;              // 0x80
    Message_141515C60* p88;              // 0x88
    Message_141518680* p90;              // 0x90
    Child98_141516A90* p98;              // 0x98
    int nA0;                             // 0xA0
};

void sub_0000000141514850(Message_141514850* pMessage);   // 0x0000000141514850
void sub_0000000141515C60(Message_141515C60* pThis);   // 0x0000000141515C60

// Clear of a protobuf lite message: its set fields, its repeated fields, the has-bits and the unknown fields.
// 0x0000000141516A90
void sub_0000000141516A90(Message_141516A90* pThis)
{
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    if (pThis->nHasBits & 0xFF)
    {
        memset(&pThis->a40, 0, 16);
        if (HasBit(pThis->nHasBits, 0))
        {
            if (pThis->p38)
                sub_0000000141514850(pThis->p38);
        }
        if (HasBit(pThis->nHasBits, 3))
        {
            if (pThis->p50)
                pThis->p50->Clear();
        }
        if (HasBit(pThis->nHasBits, 4))
        {
            if (Child58_141516A90* p58 = pThis->p58)
            {
                if (p58->nHasBits & 0x7)
                {
                    if (HasBit(p58->nHasBits, 0))
                    {
                        if (p58->p38 != pEmpty)
                            p58->p38->Clear();
                    }
                    if (HasBit(p58->nHasBits, 1))
                    {
                        if (p58->p40 != pEmpty)
                            p58->p40->Clear();
                    }
                    if (HasBit(p58->nHasBits, 2))
                    {
                        if (p58->p48 != pEmpty)
                            p58->p48->Clear();
                    }
                }
                memset(&p58->nHasBits, 0, 4);
                p58->tUnknown.Clear();
            }
        }
        if (HasBit(pThis->nHasBits, 5))
        {
            if (pThis->p60 != pEmpty)
                pThis->p60->Clear();
        }
        pThis->nA0 = 0;
        pThis->n68 = 0;
    }
    if (pThis->nHasBits & 0x3F00)
    {
        pThis->n70 = 0;
        if (HasBit(pThis->nHasBits, 9))
        {
            if (pThis->p78 != pEmpty)
                pThis->p78->Clear();
        }
        if (HasBit(pThis->nHasBits, 10))
        {
            if (pThis->p80)
                sub_0000000141515C60(pThis->p80);
        }
        if (HasBit(pThis->nHasBits, 11))
        {
            if (pThis->p88)
                sub_0000000141515C60(pThis->p88);
        }
        if (HasBit(pThis->nHasBits, 12))
        {
            if (pThis->p90)
                pThis->p90->Clear();
        }
        if (HasBit(pThis->nHasBits, 13))
        {
            if (Child98_141516A90* p98 = pThis->p98)
            {
                if (p98->nHasBits & 0x3)
                {
                    if (HasBit(p98->nHasBits, 0))
                    {
                        if (p98->p38 != pEmpty)
                            p98->p38->Clear();
                    }
                    if (HasBit(p98->nHasBits, 1))
                    {
                        if (p98->p40 != pEmpty)
                            p98->p40->Clear();
                    }
                }
                memset(&p98->nHasBits, 0, 4);
                p98->tUnknown.Clear();
            }
        }
    }
    memset(&pThis->nHasBits, 0, 4);
    pThis->tUnknown.Clear();
}
