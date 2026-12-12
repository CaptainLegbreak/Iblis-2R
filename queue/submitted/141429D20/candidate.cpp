struct ProtoString_141429D20
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_141429D20* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_141429D20
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    ProtoString_141429D20* pName;             // 0x38
    long long nValue40;                 // 0x40
    long long nValue48;                 // 0x48
    long long nValue50;                 // 0x50
    int nValue58;                       // 0x58
};

// 0x0000000141429D20
void sub_0000000141429D20(Message_141429D20* pMessage)
{
    if (pMessage->nHasBits & 0x1f)
    {
        memset(&pMessage->nValue40, 0, (char*)&pMessage->nValue58 - (char*)&pMessage->nValue40 + sizeof(pMessage->nValue58));
        if (pMessage->nHasBits & 1)
        {
            ProtoString_141429D20* pName = pMessage->pName;
            if (pName != g_0000000141DEAF58)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
