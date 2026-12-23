extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
struct String_141513EC0
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern String_141513EC0* g_0000000141DEAF58;   // 0x0000000141DEAF58
// iblis: differs ABI-identical to the verified ProString pointer

struct Message_141513EC0
{
    void* pVtable;
    String_141513EC0 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;
    char pad34[4];
    char aFields[8];
    String_141513EC0* pName;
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
            String_141513EC0* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
