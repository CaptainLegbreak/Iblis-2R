extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_1413A0800
{
    void* pVtable;                          // 0x00
    ProtoString_14132B2C0 tUnknownFields;        // 0x08
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char pad34[4];
    ProtoString_14132B2C0* pFirst;               // 0x38
    ProtoString_14132B2C0* pSecond;              // 0x40
    char aFields[5];                        // 0x48
    char pad4D[0x58 - 0x4D];
    int nRepeatedSize;                      // 0x58
    char pad5C[4];
    int n60;                                // 0x60
};

// Clears the message: the repeated field, the two strings and the scalar fields under their has-bits, then the
// has-bits and the unknown fields.
// 0x00000001413A0800
void sub_00000001413A0800(Message_1413A0800* pMessage)
{
    if (pMessage->nHasBits & 0x1f)
    {
        ProtoString_14132B2C0* pDefault = g_0000000141CFBD30;
        memset(pMessage->aFields, 0, sizeof(pMessage->aFields));
        bool bHasFirst = pMessage->nHasBits & 1;
        if (bHasFirst)
        {
            ProtoString_14132B2C0* pFirst = pMessage->pFirst;
            if (pFirst != pDefault)
                pFirst->Clear();
        }
        bool bHasSecond = (pMessage->nHasBits >> 1) & 1;
        if (bHasSecond)
        {
            ProtoString_14132B2C0* pSecond = pMessage->pSecond;
            if (pSecond != pDefault)
                pSecond->Clear();
        }
        pMessage->n60 = 0;
    }
    pMessage->nRepeatedSize = 0;
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
