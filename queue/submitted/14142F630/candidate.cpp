extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_14142F630
{
    void* pVtable;                          // 0x00
    ProtoString_1413B9650 tUnknownFields;        // 0x08
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char pad34[4];
    ProtoString_1413B9650* pFirst;               // 0x38
    ProtoString_1413B9650* pSecond;              // 0x40
    char aFields[5];                        // 0x48
    char pad4D[0x58 - 0x4D];
    int nRepeatedSize;                      // 0x58
    char pad5C[4];
    int n60;                                // 0x60
};

// Clears the message: the repeated field, the two strings and the scalar fields under their has-bits, then the
// has-bits and the unknown fields.
// 0x000000014142F630
void sub_000000014142F630(Message_14142F630* pMessage)
{
    if (pMessage->nHasBits & 0x1f)
    {
        ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        memset(pMessage->aFields, 0, sizeof(pMessage->aFields));
        bool bHasFirst = pMessage->nHasBits & 1;
        if (bHasFirst)
        {
            ProtoString_1413B9650* pFirst = pMessage->pFirst;
            if (pFirst != pDefault)
                pFirst->Clear();
        }
        bool bHasSecond = (pMessage->nHasBits >> 1) & 1;
        if (bHasSecond)
        {
            ProtoString_1413B9650* pSecond = pMessage->pSecond;
            if (pSecond != pDefault)
                pSecond->Clear();
        }
        pMessage->n60 = 0;
    }
    pMessage->nRepeatedSize = 0;
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
