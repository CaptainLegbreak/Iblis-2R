extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1411CDE20
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1411CDE20* pField);   // 0x0000000140A7D770

struct UnknownFields_1411CDE20
{
    UnknownField_1411CDE20* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1411CDE20
{
    UnknownFields_1411CDE20* pFields;        // 0x00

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

struct String_1411CDE20
{
    char* pData;
    unsigned long long nSize;

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
extern String_1411CDE20* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1411CDE20
{
    void* pVtable;                           // 0x00
    Metadata_1411CDE20 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    String_1411CDE20* pName;                 // 0x18
    int n20;                                 // 0x20
    int n24;                                 // 0x24
    int n28;                                 // 0x28
    int n2C;                                 // 0x2C
};

// Clears the message: the four scalars at +0x20 (one memset, as protobuf does for a run of scalars), the name string
// unless it is the shared empty string, the has-bits, then the unknown fields.
// 0x00000001411CDE20
void sub_00000001411CDE20(Message_1411CDE20* pMessage)
{
    if (pMessage->nHasBits & 15)
    {
        memset(&pMessage->n20, 0, reinterpret_cast<char*>(&pMessage->n2C) - reinterpret_cast<char*>(&pMessage->n20) + sizeof(pMessage->n2C));
        const bool bHasName = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasName)
        {
            String_1411CDE20* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
