void sub_00000001403EFA90(void* pA, void* pB, void* pValue, void* pD);   // 0x00000001403EFA90
void sub_0000000140404CE0(void* pA, void* pB, void* pValue);   // 0x0000000140404CE0
struct Context_140406150 { void* pVtbl; void* pA; void* pB; void* pD; };
// 0x0000000140406150
void sub_0000000140406150(Context_140406150* pContext, void** ppValue)
{
    void* pValue = *ppValue;
    sub_00000001403EFA90(pContext->pA, pContext->pB, pValue, pContext->pD);
    sub_0000000140404CE0(pContext->pA, pContext->pB, pValue);
}
