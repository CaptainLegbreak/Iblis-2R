// Constructor of a generated message: an empty name in its inline buffer, the shared defaults initialised, then its
// fields cleared with the string field pointing at the shared empty string.
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern char g_00000001418085E8[];   // 0x00000001418085E8
void sub_0000000140713320();   // 0x0000000140713320

struct Message_1413E59F0
{
    const void* pVtbl;   // 0x00
    char* pData;   // 0x08
    unsigned long long nSize;   // 0x10
    unsigned long long nCapacity;   // 0x18
    char aBuffer[0x10];   // 0x20
    void* p30;   // 0x30
    ProtoString_1413B9650* pString;   // 0x38
    void* p40;   // 0x40
    int n48;   // 0x48
};

// 0x00000001413E59F0
Message_1413E59F0* sub_00000001413E59F0(Message_1413E59F0* __restrict pThis)
{
    pThis->pVtbl = g_00000001418085E8;
    pThis->nSize = 0;
    pThis->pData = pThis->aBuffer;
    pThis->nCapacity = 0x800000000000000fULL;
    pThis->pData[0] = 0;
    sub_0000000140713320();
    pThis->pString = g_0000000141DEAF58;
    pThis->p30 = 0;
    pThis->p40 = 0;
    pThis->n48 = 0;
    return pThis;
}
