extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct ProtoString_1413B9650 { char* pData; unsigned long long nSize; };
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413D06B0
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
    ProtoString_1413B9650** pItems;                  // 0x38, repeated string
    int nItems;                                 // 0x40
    char pad44[0x50 - 0x44];
    ProtoString_1413B9650* pName;                    // 0x50
    long long nValue;                           // 0x58
};

// Protobuf Clear: resets the 64-bit field and the name (has-bits 0xE), empties the repeated strings, then the has-bits and unknown fields.
// 0x00000001413D06B0
void sub_00000001413D06B0(Message_1413D06B0* pMessage)
{
    if (pMessage->aHasBits[0] & 0xE)
    {
        memset(&pMessage->nValue, 0, sizeof(pMessage->nValue));
        if (pMessage->HasBit(2))
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
    }
    for (int i = 0; i < pMessage->nItems; i++)
    {
        ProtoString_1413B9650* pItem = pMessage->pItems[i];
        pItem->pData[0] = 0;
        pItem->nSize = 0;
    }
    pMessage->nItems = 0;
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    ProtoString_1413B9650* pUnknown = &pMessage->tUnknownFields;
    pUnknown->pData[0] = 0;
    pUnknown->nSize = 0;
}
