// Generated protobuf Clear: empties the two optional strings (has-bits 0 and 1) unless they are the shared empty string,
// empties every string of the repeated field and sets its size to 0, clears the has-bits and the unknown-fields string.

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Repeated_0000000141429180
{
    ProtoString_1413B9650** ppElements; // 0x00
    int nCount;                         // 0x08

    void Clear()
    {
        for (int i = 0; i < nCount; ++i)
        {
            ProtoString_1413B9650* pValue = ppElements[i];
            pValue->pData[0] = 0;
            pValue->nSize = 0;
        }
        nCount = 0;
    }
};

struct Message_0000000141429180
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    ProtoString_1413B9650* pFirst;      // 0x38
    ProtoString_1413B9650* pSecond;     // 0x40
    Repeated_0000000141429180 tValues;  // 0x48

    bool HasBit(int nBit) const
    {
        return (nHasBits >> nBit) & 1;
    }
};

// 0x0000000141429180
void sub_0000000141429180(Message_0000000141429180* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (pMessage->HasBit(0))
        {
            ProtoString_1413B9650* pFirst = pMessage->pFirst;
            if (pFirst != pEmpty)
            {
                pFirst->pData[0] = 0;
                pFirst->nSize = 0;
            }
        }
        if (pMessage->HasBit(1))
        {
            ProtoString_1413B9650* pSecond = pMessage->pSecond;
            if (pSecond != pEmpty)
            {
                pSecond->pData[0] = 0;
                pSecond->nSize = 0;
            }
        }
    }
    pMessage->tValues.Clear();
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
