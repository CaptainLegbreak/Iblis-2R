extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_141229790
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_141229790* pField);   // 0x0000000140A7D770

struct UnknownFields_141229790
{
    UnknownField_141229790* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_141229790
{
    UnknownFields_141229790* pFields;        // 0x00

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

struct String_141229790
{
    char* pData;
    unsigned long long nSize;

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
extern String_141229790* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_141229790
{
    void* pVtable;                           // 0x00
    Metadata_141229790 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    long long n18;                           // 0x18
    String_141229790* pName;                 // 0x20
    long long n28;                           // 0x28
    long long n30;                           // 0x30
};

// Clears the message: the scalars at +0x18 and +0x28..+0x37 and the name string unless it is the shared empty string,
// then the has-bits and the unknown fields.
// 0x0000000141229790
void sub_0000000141229790(Message_141229790* pMessage)
{
    if (pMessage->nHasBits & 15)
    {
        memset(&pMessage->n28, 0, reinterpret_cast<char*>(&pMessage->n30) - reinterpret_cast<char*>(&pMessage->n28) + sizeof(pMessage->n30));
        pMessage->n18 = 0;
        const bool bHasName = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasName)
        {
            String_141229790* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
