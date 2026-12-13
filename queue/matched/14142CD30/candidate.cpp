extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
struct String_14142CD30
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern String_14142CD30* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_14142CD30
{
    void* pVtable;
    String_14142CD30 tUnknownFields;
    char pad18[0x30 - 0x18];
    unsigned int nHasBits;
    char pad34[4];
    String_14142CD30* pName;
    char aFields[0x14];
};

// Clears the message: scalar fields, the name, the has-bits and the unknown fields.
// 0x000000014142CD30
void sub_000000014142CD30(Message_14142CD30* pMessage)
{
    if (pMessage->nHasBits & 0x3f)
    {
        memset(pMessage->aFields, 0, sizeof(pMessage->aFields));
        if (pMessage->nHasBits & 1)
        {
            String_14142CD30* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->tUnknownFields.Clear();
}
