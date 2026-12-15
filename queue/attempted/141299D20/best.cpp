extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_141299D20
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_141299D20* pField);   // 0x0000000140A7D770

struct UnknownFields_141299D20
{
    UnknownField_141299D20* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_141299D20
{
    UnknownFields_141299D20* pFields;        // 0x00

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

struct SubA_141299D20;
struct SubB_141299D20;
void sub_0000000141179810(SubA_141299D20* pMessage);   // 0x0000000141179810
void sub_000000014129B4B0(SubB_141299D20* pMessage);   // 0x000000014129B4B0

struct Message_141299D20
{
    void* pVtable;                           // 0x00
    Metadata_141299D20 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_141299D20* pA;                      // 0x18
    SubB_141299D20* pB;                      // 0x20
    int n28;                                 // 0x28
};

// Clears the message: its sub-messages (+0x18 bit 0, +0x20 bit 2) when present and an int, then the has-bits and the
// unknown fields.
// 0x0000000141299D20
void sub_0000000141299D20(Message_141299D20* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_0000000141179810(pMessage->pA);
        }
        const bool bHasB = ((pMessage->nHasBits >> 2) & 1) != 0;
        pMessage->n28 = 0;
        if (bHasB)
        {
            if (pMessage->pB)
                sub_000000014129B4B0(pMessage->pB);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
