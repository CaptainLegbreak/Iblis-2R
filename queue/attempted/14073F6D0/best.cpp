struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_000000014174E9F0[];   // 0x000000014174E9F0
void sub_0000000140713320();   // 0x0000000140713320
struct sub_000000014073F6D0_Msg
{
    void** pVtbl; void* pUnknown; int nHasBits; int nCachedSize; ProtoString_1413B9650* pA; ProtoString_1413B9650* pB; void* p28;
    ProtoString_1413B9650* pC; void* p38; void* p40; ProtoString_1413B9650* pD; void* p50;
};

// 0x000000014073F6D0
sub_000000014073F6D0_Msg* sub_000000014073F6D0(sub_000000014073F6D0_Msg* pThis)
{
    pThis->pVtbl = g_000000014174E9F0;
    pThis->pUnknown = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pThis->nHasBits = 0;
    pThis->nCachedSize = 0;
    pThis->pA = pEmpty;
    pThis->pB = pEmpty;
    pThis->pC = pEmpty;
    pThis->pD = pEmpty;
    pThis->p28 = 0;
    pThis->p38 = 0;
    pThis->p40 = 0;
    pThis->p50 = 0;
    return pThis;
}
