extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_141251750
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_141251750* pField);   // 0x0000000140A7D770

struct UnknownFields_141251750
{
    UnknownField_141251750* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_141251750
{
    UnknownFields_141251750* pFields;        // 0x00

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

struct SubA_141251750;
struct SubB_141251750;
void sub_0000000141253420(SubA_141251750* pMessage);   // 0x0000000141253420
void sub_0000000141254D90(SubB_141251750* pMessage);   // 0x0000000141254D90

struct Message_141251750
{
    void* pVtable;                           // 0x00
    Metadata_141251750 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_141251750* pA;                      // 0x18
    SubB_141251750* pB;                      // 0x20
};

// Clears the message: its two sub-messages when present, then the has-bits and the unknown fields.
// 0x0000000141251750
void sub_0000000141251750(Message_141251750* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_0000000141253420(pMessage->pA);
        }
        const bool bHasB = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasB)
        {
            if (pMessage->pB)
                sub_0000000141254D90(pMessage->pB);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
