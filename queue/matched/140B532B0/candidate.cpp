struct Ctx_140B532B0 { void* p0; int n8; char aC[0xC]; void* p18; void* p20; };
void sub_0000000140B530A0(void* a, void* b, void* c, void* d, int e, char* f); // 0x0000000140B530A0

// 0x0000000140B532B0
void sub_0000000140B532B0(Ctx_140B532B0* pCtx, void** ppValue)
{
    sub_0000000140B530A0(pCtx->p18, pCtx->p20, *ppValue, pCtx->p0, pCtx->n8, pCtx->aC);
}
