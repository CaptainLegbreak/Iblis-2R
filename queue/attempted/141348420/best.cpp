extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct String_1406DCD20
{
    char* pData;               // 0x00
    unsigned long long nSize;  // 0x08

    void clear()
    {
        *pData = 0;
        nSize = 0;
    }
};

// the shared empty string
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

#define ZR_HELPER_(f) reinterpret_cast<char*>(&f)
#define ZR_(first, last) memset(&first, 0, ZR_HELPER_(last) - ZR_HELPER_(first) + sizeof(last))

// A generated lite message.
struct Message_141348420
{
    void* pVtbl;                            // 0x00
    String_1406DCD20 tUnknownFields;        // 0x08
    char a18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char a34[0x04];
    String_1406DCD20* pFirst;               // 0x38 (bit 0)
    String_1406DCD20* pThird;               // 0x40 (bit 2)
    unsigned long long nSecond;             // 0x48
    String_1406DCD20* pFifth;               // 0x50 (bit 4)
    unsigned long long nFourth;             // 0x58
    bool bSixth;                            // 0x60
    bool b61;                               // 0x61
    bool b62;                               // 0x62
    bool b63;                               // 0x63
    bool b64;                               // 0x64
    bool b65;                               // 0x65
    bool b66;                               // 0x66
    bool b67;                               // 0x67
    String_1406DCD20* pTenth;               // 0x68 (bit 9)
    unsigned long long n70;                 // 0x70
    unsigned long long n78;                 // 0x78
    int n80;                                // 0x80

    void Clear();
};

// 0x0000000141348420
void Message_141348420::Clear()
{
    String_1406DCD20* pEmpty = reinterpret_cast<String_1406DCD20*>(g_0000000141CFBD30);
    if (nHasBits & 0xFF)
    {
        ZR_(nSecond, nSecond);
        ZR_(nFourth, bSixth);
        if (*(unsigned char*)&nHasBits & 1)
        {
            if (pFirst != pEmpty)
                pFirst->clear();
        }
        if ((unsigned char)(nHasBits >> 2) & 1)
        {
            if (pThird != pEmpty)
                pThird->clear();
        }
        if ((unsigned char)(nHasBits >> 4) & 1)
        {
            if (pFifth != pEmpty)
                pFifth->clear();
        }
    }
    if (nHasBits & 0x3F00)
    {
        ZR_(b61, b67);
        ZR_(n70, n80);
        if ((unsigned char)(nHasBits >> 9) & 1)
        {
            if (pTenth != pEmpty)
                pTenth->clear();
        }
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknownFields.clear();
}
