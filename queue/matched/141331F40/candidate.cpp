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

    void Message_141330F30::Clear();   // 0x0000000141330F30
};


struct Child_141331F40
{
    void* pVtbl;                        // 0x00
    ProtoString_141330F30 tUnknown;     // 0x08
    char aPad18[0x18];                  // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    Message_141330F30* pFirst;          // 0x38
    Message_141330F30* pSecond;         // 0x40

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }

    void Clear()
    {
        if (aHasBits[0] & 3)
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
        }
        memset(aHasBits, 0, sizeof(aHasBits));
        tUnknown.Clear();
    }
};

struct RepeatedInt_141331F40
{
    int* pElements;                     // 0x00
    int nCount;                         // 0x08
    int nAllocated;                     // 0x0C

    void Clear()
    {
        nCount = 0;
    }
};

struct Message_141331F40
{
    void* pVtbl;                        // 0x00
    ProtoString_141330F30 tUnknown;     // 0x08
    char aPad18[0x18];                  // 0x18
    unsigned int aHasBits[1];           // 0x30
    int nCachedSize;                    // 0x34
    RepeatedInt_141331F40 tFirstList;   // 0x38
    int nValue;                         // 0x48
    bool bFlag;                         // 0x4C
    RepeatedInt_141331F40 tSecondList;  // 0x50
    Child_141331F40* pChild;            // 0x60
    int nOther;                         // 0x68

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }
};

// The message's Clear(): resets the scalar fields and the child message when any of their has-bits is set,
// empties both repeated lists, then the has-bits and unknown fields.
// 0x0000000141331F40
void sub_0000000141331F40(Message_141331F40* pThis)
{
    if (pThis->aHasBits[0] & 0x39)
    {
        memset(&pThis->nValue, 0, reinterpret_cast<char*>(&pThis->bFlag) - reinterpret_cast<char*>(&pThis->nValue) + sizeof(pThis->bFlag));
        pThis->nOther = 0;
        if (pThis->HasBit(5))
        {
            if (pThis->pChild != nullptr)
                pThis->pChild->Clear();
        }
    }
    pThis->tFirstList.Clear();
    pThis->tSecondList.Clear();
    memset(pThis->aHasBits, 0, sizeof(pThis->aHasBits));
    pThis->tUnknown.Clear();
}
