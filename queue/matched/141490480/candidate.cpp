extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08

    void clear()
    {
        *pData = 0;
        nSize = 0;
    }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_141490480
{
    const void* pVTable;            // 0x00
    ProtoString_14132B2C0 unknown;  // 0x08, unknown fields
    long long nCapacity;            // 0x18
    char aInline[16];               // 0x20
    unsigned int aHasBits[1];       // 0x30
    int nCachedSize;                // 0x34
    ProtoString_14132B2C0* pFirst;  // 0x38
    ProtoString_14132B2C0* pSecond; // 0x40
    ProtoString_14132B2C0* pThird;  // 0x48
    ProtoString_14132B2C0* pFourth; // 0x50
    int nValue58;                   // 0x58
    int nValue5C;                   // 0x5C
    long long nValue60;             // 0x60

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }
};

// The message's Clear(): resets the scalar fields and empties each present string field, then the has-bits and
// unknown fields.
// 0x0000000141490480
void sub_0000000141490480(Message_141490480* pThis)
{
    if (pThis->aHasBits[0] & 0x7F)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        memset(&pThis->nValue58, 0, reinterpret_cast<char*>(&pThis->nValue60) - reinterpret_cast<char*>(&pThis->nValue58) + sizeof(pThis->nValue60));
        if (pThis->HasBit(0))
        {
            if (pThis->pFirst != pEmpty)
                pThis->pFirst->clear();
        }
        if (pThis->HasBit(1))
        {
            if (pThis->pSecond != pEmpty)
                pThis->pSecond->clear();
        }
        if (pThis->HasBit(2))
        {
            if (pThis->pThird != pEmpty)
                pThis->pThird->clear();
        }
        if (pThis->HasBit(3))
        {
            if (pThis->pFourth != pEmpty)
                pThis->pFourth->clear();
        }
    }
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->unknown.clear();
}
