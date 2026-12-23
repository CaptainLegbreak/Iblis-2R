extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
struct ProtoString_1413B9650
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs ABI-identical to the verified ProString pointer

struct Message_141513EC0
{
    void* pVtable;
    ProtoString_1413B9650 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;
    char pad34[4];
    char aFields[8];
    ProtoString_1413B9650* pName;
    int n48;
};

// Clears the message: scalar fields, the name, the has-bits and the unknown fields.
// 0x0000000141513EC0
void sub_0000000141513EC0(Message_141513EC0* pMessage)
{
    if (pMessage->nHasBits & 0xF)
    {
        memset(pMessage->aFields, 0, sizeof(pMessage->aFields));
        pMessage->n48 = 0;
        const bool bHasName = ((pMessage->nHasBits >> 3) & 1) != 0;
        if (bHasName)
        {
            ProtoString_1413B9650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
