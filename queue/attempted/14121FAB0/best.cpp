extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_14121FAB0
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_14121FAB0* pField);   // 0x0000000140A7D770

struct UnknownFields_14121FAB0
{
    UnknownField_14121FAB0* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_14121FAB0
{
    UnknownFields_14121FAB0* pFields;        // 0x00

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

struct SubA_14121FAB0;
void sub_00000001407245B0(void* pField);   // 0x00000001407245B0
void sub_0000000141179810(SubA_14121FAB0* pMessage);   // 0x0000000141179810

struct Message_14121FAB0
{
    void* pVtable;                           // 0x00
    Metadata_14121FAB0 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_14121FAB0* pA;                      // 0x18
    char aRepeated20[0x18];                  // 0x20
    SubA_14121FAB0* pB;                      // 0x38
};

// Clears the message: its two sub-messages (+0x18, +0x38) when present, the repeated field at +0x20 (0x1407245B0),
// then the has-bits and the unknown fields.
// 0x000000014121FAB0
void sub_000000014121FAB0(Message_14121FAB0* pMessage)
{
    if (pMessage->nHasBits & 5)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_0000000141179810(pMessage->pA);
        }
        const bool bHasB = ((pMessage->nHasBits >> 2) & 1) != 0;
        if (bHasB)
        {
            if (pMessage->pB)
                sub_0000000141179810(pMessage->pB);
        }
    }
    sub_00000001407245B0(pMessage->aRepeated20);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
