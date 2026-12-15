extern "C" void* memset(void* pDest, int nValue, unsigned long long nCount);
#pragma intrinsic(memset)

struct UnknownField_14117F650
{
    char aData[0x10];
};
void sub_0000000140A7D770(UnknownField_14117F650* pField);   // 0x0000000140A7D770

struct UnknownFields_14117F650
{
    UnknownField_14117F650* pFields;         // 0x00
    unsigned long long nCount;               // 0x08
};

struct String_14117F650
{
    char* pData;
    unsigned long long nSize;
    void Clear() { pData[0] = 0; nSize = 0; }
};
extern String_14117F650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_14117F650
{
    void* pVtable;                           // 0x00
    UnknownFields_14117F650* pUnknownFields; // 0x08
    unsigned int nHasBits;                   // 0x10
    int nCachedSize;                         // 0x14
    String_14117F650* pName;                 // 0x18
    long long n20;                           // 0x20
    char pad28[0x08];
    int n30;                                 // 0x30
    char pad34[0x04];
    int n38;                                 // 0x38
};

// Clears the message: the fields in the first has-bits byte, the name, the field at 0x30, the has-bits, then the
// unknown fields.
// 0x000000014117F650
void sub_000000014117F650(Message_14117F650* pMessage)
{
    if (pMessage->nHasBits & 0xDF)
    {
        pMessage->n20 = 0;
        pMessage->n38 = 0;
        if ((pMessage->nHasBits & 1) != 0)
        {
            String_14117F650* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
                pName->Clear();
        }
    }
    pMessage->n30 = 0;
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nCount; ++i)
            sub_0000000140A7D770(&pMessage->pUnknownFields->pFields[i]);
        pMessage->pUnknownFields->nCount = 0;
    }
}
