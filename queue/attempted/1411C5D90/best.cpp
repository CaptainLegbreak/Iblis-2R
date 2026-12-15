extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)
struct UnknownField_1411C5D90
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1411C5D90* pField);   // 0x0000000140A7D770

struct UnknownFields_1411C5D90
{
    UnknownField_1411C5D90* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

struct SubA_1411C5D90;
struct SubA_1411C5D90;
void sub_0000000141179810(SubA_1411C5D90* pMessage);   // 0x0000000141179810

struct Message_1411C5D90
{
    void* pVtable;                           // 0x00
    UnknownFields_1411C5D90* pUnknownFields; // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_1411C5D90* pA;                      // 0x18
    SubA_1411C5D90* pB;                      // 0x20
};

// Clears the message: its two sub-messages when present, the has-bits, then the unknown fields.
// 0x00000001411C5D90
void sub_00000001411C5D90(Message_1411C5D90* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_0000000141179810(pMessage->pA);
        }
        const bool bHasB = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasB)
        {
            if (pMessage->pB)
                sub_0000000141179810(pMessage->pB);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nCount; ++i)
            sub_0000000140A7D770(&pMessage->pUnknownFields->pFields[i]);
        pMessage->pUnknownFields->nCount = 0;
    }
}
