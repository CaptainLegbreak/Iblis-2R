extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_1411E60C0
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_1411E60C0* pField);   // 0x0000000140A7D770

struct UnknownFields_1411E60C0
{
    UnknownField_1411E60C0* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

struct SubA_1411E60C0;
struct SubB_1411E60C0;
void sub_0000000140752410(SubA_1411E60C0* pMessage);   // 0x0000000140752410
void sub_000000014119CD90(SubB_1411E60C0* pMessage);   // 0x000000014119CD90
void sub_00000001407245B0(void* pField);   // 0x00000001407245B0

struct Message_1411E60C0
{
    void* pVtable;                           // 0x00
    UnknownFields_1411E60C0* pUnknownFields; // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    SubA_1411E60C0* pA;                      // 0x18
    SubB_1411E60C0* pB;                      // 0x20
    char aRepeated28[0x18];                  // 0x28
};

// Clears the message: its two sub-messages when present, the repeated field at +0x28 (0x1407245B0), then the has-bits and the unknown fields.
// 0x00000001411E60C0
void sub_00000001411E60C0(Message_1411E60C0* pMessage)
{
    if (pMessage->nHasBits & 3)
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
    }
    sub_00000001407245B0(pMessage->aRepeated28);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nCount; ++i)
            sub_0000000140A7D770(&pMessage->pUnknownFields->pFields[i]);
        pMessage->pUnknownFields->nCount = 0;
    }
}
