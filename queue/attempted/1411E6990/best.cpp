extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1411E6990
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1411E6990* pField);   // 0x0000000140A7D770

struct UnknownFields_1411E6990
{
    UnknownField_1411E6990* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1411E6990
{
    UnknownFields_1411E6990* pFields;        // 0x00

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

struct SubA_1411E6990;
struct SubB_1411E6990;
void sub_0000000140752410(SubA_1411E6990* pMessage);   // 0x0000000140752410
void sub_000000014119CD90(SubB_1411E6990* pMessage);   // 0x000000014119CD90

struct Message_1411E6990
{
    void* pVtable;                           // 0x00
    Metadata_1411E6990 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_1411E6990* pA;                      // 0x18
    SubB_1411E6990* pB;                      // 0x20
    int n28;                                 // 0x28
};

// Clears the message: its two sub-messages when present and an int back to its default of 1, then the has-bits and the unknown fields.
// 0x00000001411E6990
void sub_00000001411E6990(Message_1411E6990* pMessage)
{
    if (pMessage->nHasBits & 7)
    {
        if ((pMessage->nHasBits & 1) != 0)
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
        pMessage->n28 = 1;
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
