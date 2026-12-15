extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_14125B490
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_14125B490* pField);   // 0x0000000140A7D770

struct UnknownFields_14125B490
{
    UnknownField_14125B490* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_14125B490
{
    UnknownFields_14125B490* pFields;        // 0x00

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

struct SubA_14125B490;
void sub_0000000140754770(SubA_14125B490* pMessage);   // 0x0000000140754770

struct Message_14125B490
{
    void* pVtable;                           // 0x00
    Metadata_14125B490 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_14125B490* pA;                      // 0x18
    SubA_14125B490* pB;                      // 0x20
};

// Clears the message: its two sub-messages when present, then the has-bits and the unknown fields.
// 0x000000014125B490
void sub_000000014125B490(Message_14125B490* pMessage)
{
    if (pMessage->nHasBits & 3)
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
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
