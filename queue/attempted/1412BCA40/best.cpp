extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1412BCA40
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1412BCA40* pField);   // 0x0000000140A7D770

struct UnknownFields_1412BCA40
{
    UnknownField_1412BCA40* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_1412BCA40
{
    UnknownFields_1412BCA40* pFields;        // 0x00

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

struct SubA_1412BCA40;
struct SubB_1412BCA40;
void sub_000000014073EF30(SubA_1412BCA40* pMessage);   // 0x000000014073EF30
void sub_000000014119CD90(SubB_1412BCA40* pMessage);   // 0x000000014119CD90

struct Message_1412BCA40
{
    void* pVtable;                           // 0x00
    Metadata_1412BCA40 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_1412BCA40* pA;                      // 0x18
    SubB_1412BCA40* pB;                      // 0x20
};

// Clears the message: its two sub-messages when present, then the has-bits and the unknown fields.
// 0x00000001412BCA40
void sub_00000001412BCA40(Message_1412BCA40* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_000000014073EF30(pMessage->pA);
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
