// Generated protobuf Clear: empties the optional string (has-bit 0) unless it is the shared empty string, empties
// every string of the repeated field and sets its size to 0, clears the has-bits and the unknown-fields string.

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Repeated_00000001413C1870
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

struct Message_00000001413C1870
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    ProtoString_1413B9650* pName;       // 0x38
    Repeated_00000001413C1870 tValues;  // 0x40
};

// 0x00000001413C1870
void sub_00000001413C1870(Message_00000001413C1870* pMessage)
{
    if (pMessage->nHasBits & 1)
    {
        ProtoString_1413B9650* pName = pMessage->pName;
        if (pName != g_0000000141DEAF58)
        {
            pName->pData[0] = 0;
            pName->nSize = 0;
        }
    }
    pMessage->tValues.Clear();
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
