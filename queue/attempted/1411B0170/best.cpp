extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1411B0170
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1411B0170* pField);   // 0x0000000140A7D770

struct UnknownFields_1411B0170
{
    UnknownField_1411B0170* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1411B0170
{
    UnknownFields_1411B0170* pFields;        // 0x00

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

struct String_1411B0170
{
    char* pData;
    unsigned long long nSize;

    void Clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
extern String_1411B0170* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1411B0170
{
    void* pVtable;                           // 0x00
    Metadata_1411B0170 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    String_1411B0170* pName;                 // 0x18
    long long n20;                           // 0x20
    int n28;                                 // 0x28
};

// Clears the message: the name string (unless it is the shared empty string) and two scalars back to their
// defaults (0 and 10), the has-bits, then the unknown fields.
// 0x00000001411B0170
void sub_00000001411B0170(Message_1411B0170* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            String_1411B0170* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
        pMessage->n20 = 0;
        pMessage->n28 = 10;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
