extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
struct ProtoString_14132B2C0
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_141485880
{
    void* pVtable;
    ProtoString_14132B2C0 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;
    char pad34[4];
    char aFields[8];
    ProtoString_14132B2C0* pName;
    int n48;
};

// Clears the message: scalar fields, the name, the has-bits and the unknown fields.
// 0x0000000141485880
void sub_0000000141485880(Message_141485880* pMessage)
{
    if (pMessage->nHasBits & 0xF)
    {
        memset(pMessage->aFields, 0, sizeof(pMessage->aFields));
        pMessage->n48 = 0;
        const bool bHasName = ((pMessage->nHasBits >> 3) & 1) != 0;
        if (bHasName)
        {
            ProtoString_14132B2C0* pName = pMessage->pName;
            if (pName != g_0000000141CFBD30)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
