extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_141330F30
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

struct ChildMessage_141330F30
{
    void* pVtbl;                        // 0x00
    ProtoString_141330F30 tUnknown;     // 0x08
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

struct Message_141330F30
{
    void* pVtbl;                        // 0x00
    ProtoString_141330F30 tUnknown;     // 0x08
    char aPad18[0x18];                  // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    ChildMessage_141330F30* pFirst;     // 0x38
    ChildMessage_141330F30* pSecond;    // 0x40
    ChildMessage_141330F30* pThird;     // 0x48

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear();
};

// 0x0000000141330F30
void Message_141330F30::Clear()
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
