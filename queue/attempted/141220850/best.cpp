extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_141220850
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_141220850* pField);   // 0x0000000140A7D770

struct UnknownFields_141220850
{
    UnknownField_141220850* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

// The unknown-field holder at +0x08 (inline clear).
struct Metadata_141220850
{
    UnknownFields_141220850* pFields;        // 0x00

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

struct SubA_141220850;
void sub_00000001407245B0(void* pField);   // 0x00000001407245B0
void sub_0000000141179810(SubA_141220850* pMessage);   // 0x0000000141179810

struct Message_141220850
{
    void* pVtable;                           // 0x00
    Metadata_141220850 tMetadata;            // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_141220850* pA;                      // 0x18
    char aRepeated20[0x18];                  // 0x20
    char pad38[8];
    int nRepeated40Size;                     // 0x40
    char pad44[4];
    char aRepeated48[0x18];                  // 0x48
    long long n60;                           // 0x60
};

// Clears the message: its sub-message (+0x18) when present and the scalar at +0x60, the repeated fields at +0x20 and
// +0x48 (0x1407245B0) and the repeated scalars at +0x40 (size only), then the has-bits and the unknown fields.
// 0x0000000141220850
void sub_0000000141220850(Message_141220850* pMessage)
{
    if (pMessage->nHasBits & 0x11)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_0000000141179810(pMessage->pA);
        }
        pMessage->n60 = 0;
    }
    sub_00000001407245B0(pMessage->aRepeated20);
    pMessage->nRepeated40Size = 0;
    sub_00000001407245B0(pMessage->aRepeated48);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tMetadata.Clear();
}
