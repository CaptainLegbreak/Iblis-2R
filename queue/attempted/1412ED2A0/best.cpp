extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1412ED2A0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

struct ChildMessage_1412ED2A0
{
    void* pVtbl;                        // 0x00
    ProtoString_1412ED2A0 tUnknown;     // 0x08
    char aPad18[0x18];                  // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    char aFields[2];                    // 0x38

    void Clear()
    {
        memset(aFields, 0, sizeof(aFields));
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct Message_1412ED2A0
{
    void* pVtbl;                        // 0x00
    ProtoString_1412ED2A0 tUnknown;     // 0x08
    char aPad18[0x18];                  // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    ChildMessage_1412ED2A0* pFirst;     // 0x38
    ChildMessage_1412ED2A0* pSecond;    // 0x40
    ChildMessage_1412ED2A0* pThird;     // 0x48

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x00000001412ED2A0
void Message_1412ED2A0::Clear()
{
    if (aHasBits[0] & 7)
    {
        if (HasBit(0))
        {
            if (pFirst != nullptr)
                pFirst->Clear();
        }
        if (HasBit(1))
        {
            if (pSecond != nullptr)
                pSecond->Clear();
        }
        if (HasBit(2))
        {
            if (pThird != nullptr)
                pThird->Clear();
        }
    }
    memset(aHasBits, 0, sizeof(aHasBits));
    tUnknown.Clear();
}
