extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct ProtoString_1413B9650 { char* pData; unsigned long long nSize; };
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413C2AB0
{
    void* pVtable;
    ProtoString_1413B9650 tUnknownFields;            // 0x08
    char pad18[0x30 - 0x18];
    unsigned int aHasBits[1];                   // 0x30

    bool HasBit(int nBit) const
    {
        return (aHasBits[0] >> nBit) & 1;
    }
    char pad34[4];
    ProtoString_1413B9650* pFirst;                   // 0x38
    ProtoString_1413B9650* pSecond;                  // 0x40
    ProtoString_1413B9650* pThird;                   // 0x48
};

// Protobuf Clear: empties the three string fields that are set (has-bits 0x7), then the has-bits and unknown fields.
// 0x00000001413C2AB0
void sub_00000001413C2AB0(Message_1413C2AB0* pMessage)
{
    if (pMessage->aHasBits[0] & 0x7)
    {
        ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        if (pMessage->HasBit(0))
        {
            ProtoString_1413B9650* pString = pMessage->pFirst;
            if (pDefault != pString)
            {
                pString->pData[0] = 0;
                pString->nSize = 0;
            }
        }
        if (pMessage->HasBit(1))
        {
            ProtoString_1413B9650* pString = pMessage->pSecond;
            if (pDefault != pString)
            {
                pString->pData[0] = 0;
                pString->nSize = 0;
            }
        }
        if (pMessage->HasBit(2))
        {
            ProtoString_1413B9650* pString = pMessage->pThird;
            if (pDefault != pString)
            {
                pString->pData[0] = 0;
                pString->nSize = 0;
            }
        }
    }
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    ProtoString_1413B9650* pUnknown = &pMessage->tUnknownFields;
    pUnknown->pData[0] = 0;
    pUnknown->nSize = 0;
}
