extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1411E2150
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1411E2150* pField);   // 0x0000000140A7D770

struct UnknownFields_1411E2150
{
    UnknownField_1411E2150* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1411E2150
{
    UnknownFields_1411E2150* pFields;        // 0x00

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

struct SubA_1411E2150;
struct SubB_1411E2150;
void sub_0000000140752410(SubA_1411E2150* pMessage);   // 0x0000000140752410
void sub_000000014119CD90(SubB_1411E2150* pMessage);   // 0x000000014119CD90

struct Message_1411E2150
{
    void* pVtable;                           // 0x00
    Metadata_1411E2150 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_1411E2150* pA;                      // 0x18
    SubB_1411E2150* pB;                      // 0x20
    int n28;                                 // 0x28
};

// Clears the message: an int and its two sub-messages when present, then the has-bits and the unknown fields.
// 0x00000001411E2150
void sub_00000001411E2150(Message_1411E2150* pMessage)
{
    if (pMessage->nHasBits & 0x3f)
    {
        memset(&pMessage->n28, 0, sizeof(pMessage->n28));
        const bool bHasA = (pMessage->nHasBits & 1) != 0;
        if (bHasA)
        {
            if (pMessage->pA)
                sub_0000000140752410(pMessage->pA);
        }
        const bool bHasB = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasB)
        {
            if (pMessage->pB)
                sub_000000014119CD90(pMessage->pB);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
