struct Ctx_140BCD650 { void* p0; int n8; char aC[0xC]; void* p18; void* p20; };
void sub_0000000140BCD440(void* a, void* b, void* c, void* d, int e, char* f); // 0x0000000140BCD440

// 0x0000000140BCD650
void sub_0000000140BCD650(Ctx_140BCD650* pCtx, void** ppValue)
{
    sub_0000000140BCD440(pCtx->p18, pCtx->p20, *ppValue, pCtx->p0, pCtx->n8, pCtx->aC);
}
