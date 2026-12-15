extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1412010B0
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1412010B0* pField);   // 0x0000000140A7D770

struct UnknownFields_1412010B0
{
    UnknownField_1412010B0* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1412010B0
{
    UnknownFields_1412010B0* pFields;        // 0x00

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

struct SubA_1412010B0;
void sub_0000000140754770(SubA_1412010B0* pMessage);   // 0x0000000140754770

struct Message_1412010B0
{
    void* pVtable;                           // 0x00
    Metadata_1412010B0 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_1412010B0* pA;                      // 0x18
    SubA_1412010B0* pB;                      // 0x20
    long long n28;                           // 0x28
};

// Clears the message: its two sub-messages when present and a 64-bit scalar, then the has-bits and the unknown fields.
// 0x00000001412010B0
void sub_00000001412010B0(Message_1412010B0* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_0000000140754770(pMessage->pA);
        }
        const bool bHasB = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasB)
        {
            if (pMessage->pB)
                sub_0000000140754770(pMessage->pB);
        }
        pMessage->n28 = 0;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
