struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413BD880
{
    void* pVtable;                      // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    char pad18[0x18];                   // 0x18
    unsigned int nHasBits;              // 0x30
    long long nValue38;                 // 0x38
    long long nValue40;                 // 0x40
    long long nValue48;                 // 0x48
    int nValue50;                       // 0x50
    bool bValue54;                      // 0x54
    ProtoString_1413B9650* pName;       // 0x58
};

// 0x00000001413BD880
void sub_00000001413BD880(Message_1413BD880* pMessage)
{
    if (pMessage->nHasBits & 0xff)
    {
        memset(&pMessage->nValue38, 0, (char*)&pMessage->bValue54 - (char*)&pMessage->nValue38 + sizeof(pMessage->bValue54));
        if ((bool)((pMessage->nHasBits >> 7) & 1))
        {
            ProtoString_1413B9650* pName = pMessage->pName;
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
