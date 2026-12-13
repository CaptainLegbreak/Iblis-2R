struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern void* g_000000014180C2B0[];   // 0x000000014180C2B0
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void sub_0000000140713320();   // 0x0000000140713320

struct Message_141410650
{
    void** pVtable;                     // 0x00
    char* pUnknownData;                 // 0x08
    unsigned long long nUnknownSize;    // 0x10
    unsigned long long nUnknownCapacity;// 0x18
    char szUnknownBuffer[16];           // 0x20
    unsigned int nHasBits;             // 0x30
    int nCachedSize;                    // 0x34
    ProtoString_1413B9650* pName;       // 0x38
    ProtoString_1413B9650* pValue;      // 0x40
};

// 0x0000000141410650
Message_141410650* sub_0000000141410650(Message_141410650* pMessage)
{
    pMessage->nUnknownSize = 0;
    pMessage->pVtable = g_000000014180C2B0;
    pMessage->pUnknownData = pMessage->szUnknownBuffer;
    pMessage->nUnknownCapacity = 0x800000000000000fULL;
    pMessage->pUnknownData[0] = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
    pMessage->nHasBits = 0;
    pMessage->nCachedSize = 0;
    pMessage->pName = pDefault;
    pMessage->pValue = pDefault;
    return pMessage;
}
