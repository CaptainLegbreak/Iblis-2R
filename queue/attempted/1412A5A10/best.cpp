extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1412A5A10
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1412A5A10* pField);   // 0x0000000140A7D770

struct UnknownFields_1412A5A10
{
    UnknownField_1412A5A10* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x30 (inline clear).
struct Metadata_1412A5A10
{
    UnknownFields_1412A5A10* pFields;        // 0x00

    void ClearFallback()
    {
        for (int i = 0; i < pFields->nCount; ++i)
            sub_0000000140A7D770(&pFields->pFields[i]);
        pFields->nCount = 0;
    }

    void Clear()
    {
        if (pFields != 0)
            ClearFallback();
    }
};

struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

inline void ClearString(ProtoString_1413B9650* pString)
{
    pString->pData[0] = 0;
    pString->nSize = 0;
}

void sub_0000000140AAA880(void* pObject);   // 0x0000000140AAA880

struct Message_1412A5A10
{
    void* pVtable;                           // 0x00
    char aRepeated08[0x28];                  // 0x08
    Metadata_1412A5A10 tMetadata;            // 0x30
    unsigned int nHasBits;                   // 0x38
    int nCachedSize;                         // 0x3C
    ProtoString_1413B9650* pName;            // 0x40
    long long n48;                           // 0x48
};

// Clears the message: the repeated field at +0x08 (0x140AAA880), then the name string (unless it is the shared empty
// string) and a 64-bit field, the has-bits, then the unknown fields.
// 0x00000001412A5A10
void sub_00000001412A5A10(Message_1412A5A10* pMessage)
{
    sub_0000000140AAA880(pMessage->aRepeated08);
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                ClearString(pName);
        }
        pMessage->n48 = 0;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
