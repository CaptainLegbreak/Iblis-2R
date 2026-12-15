extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1412BB640
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1412BB640* pField);   // 0x0000000140A7D770

struct UnknownFields_1412BB640
{
    UnknownField_1412BB640* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1412BB640
{
    UnknownFields_1412BB640* pFields;        // 0x00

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

void sub_00000001407245B0(void* pField);   // 0x00000001407245B0

struct Message_1412BB640
{
    void* pVtable;                           // 0x00
    Metadata_1412BB640 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    ProtoString_1413B9650* pName;                 // 0x18
    char aRepeated20[0x18];                  // 0x20
    int n38;                                 // 0x38
};

// Clears the message: the name string (unless it is the shared empty string) and an int back to its default of 1,
// the repeated field at +0x20 (0x1407245B0), the has-bits, then the unknown fields.
// 0x00000001412BB640
void sub_00000001412BB640(Message_1412BB640* pMessage)
{
    if (pMessage->nHasBits & 5)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                ClearString(pName);
        }
        pMessage->n38 = 1;
    }
    sub_00000001407245B0(pMessage->aRepeated20);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
