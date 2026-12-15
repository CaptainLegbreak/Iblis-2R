extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1412090C0
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1412090C0* pField);   // 0x0000000140A7D770

struct UnknownFields_1412090C0
{
    UnknownField_1412090C0* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1412090C0
{
    UnknownFields_1412090C0* pFields;        // 0x00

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

struct String_1412090C0
{
    char* pData;
    unsigned long long nSize;

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
extern String_1412090C0* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1412090C0
{
    void* pVtable;                           // 0x00
    Metadata_1412090C0 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    long long n18;                           // 0x18
    String_1412090C0* pName;                 // 0x20
    int n28;                                 // 0x28
};

// Clears the message: the scalars at +0x18 and +0x28, the name string unless it is the shared empty string, the
// has-bits, then the unknown fields.
// 0x00000001412090C0
void sub_00000001412090C0(Message_1412090C0* pMessage)
{
    if (pMessage->nHasBits & 15)
    {
        memset(&pMessage->n18, 0, sizeof(pMessage->n18));
        memset(&pMessage->n28, 0, sizeof(pMessage->n28));
        const bool bHasName = ((pMessage->nHasBits >> 3) & 1) != 0;
        if (bHasName)
        {
            String_1412090C0* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
