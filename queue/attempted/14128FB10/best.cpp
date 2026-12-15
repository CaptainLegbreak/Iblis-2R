extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_14128FB10
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_14128FB10* pField);   // 0x0000000140A7D770

struct UnknownFields_14128FB10
{
    UnknownField_14128FB10* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_14128FB10
{
    UnknownFields_14128FB10* pFields;        // 0x00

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

struct String_14128FB10
{
    char* pData;
    unsigned long long nSize;

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
extern String_14128FB10* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_14128FB10
{
    void* pVtable;                           // 0x00
    Metadata_14128FB10 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    int n18;                                 // 0x18
    bool b1C;                                // 0x1C
    bool b1D;                                // 0x1D
    bool b1E;                                // 0x1E
    String_14128FB10* pName;                 // 0x20
};

// Clears the message: three flags, an int back to its default of 1 and the name string unless it is the shared empty
// string, then the has-bits and the unknown fields.
// 0x000000014128FB10
void sub_000000014128FB10(Message_14128FB10* pMessage)
{
    if (pMessage->nHasBits & 0x1f)
    {
        memset(&pMessage->b1C, 0, reinterpret_cast<char*>(&pMessage->b1E) - reinterpret_cast<char*>(&pMessage->b1C) + sizeof(pMessage->b1E));
        pMessage->n18 = 1;
        const bool bHasName = ((pMessage->nHasBits >> 4) & 1) != 0;
        if (bHasName)
        {
            String_14128FB10* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
