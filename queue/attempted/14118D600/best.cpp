extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)
struct UnknownField_14118D600
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_14118D600* pField);   // 0x0000000140A7D770

struct UnknownFields_14118D600
{
    UnknownField_14118D600* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

struct SubA_14118D600;
struct SubA_14118D600;
void sub_0000000140D69D40(SubA_14118D600* pMessage);   // 0x0000000140D69D40

struct Message_14118D600
{
    void* pVtable;                           // 0x00
    UnknownFields_14118D600* pUnknownFields; // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_14118D600* pA;                      // 0x18
    SubA_14118D600* pB;                      // 0x20
};

// Clears the message: its two sub-messages when present, the has-bits, then the unknown fields.
// 0x000000014118D600
void sub_000000014118D600(Message_14118D600* pMessage)
{
    if (pMessage->nHasBits & 3)
    {
        if ((pMessage->nHasBits & 1) != 0)
        {
            if (pMessage->pA)
                sub_0000000140D69D40(pMessage->pA);
        }
        const bool bHasB = ((pMessage->nHasBits >> 1) & 1) != 0;
        if (bHasB)
        {
            if (pMessage->pB)
                sub_0000000140D69D40(pMessage->pB);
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
