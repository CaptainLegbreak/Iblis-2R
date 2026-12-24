struct Functor_14106A2F0
{
    void* vtbl;
    void (*pfn)(void*, void*, void*, void*);
    char a[0x28];
    char b[0x18];
    char c[0x28];
    void* pContext;
};

// 0x000000014106A2F0
void sub_000000014106A2F0(Functor_14106A2F0* pThis)
{
    pThis->pfn(pThis->pContext, pThis->c, pThis->b, pThis->a);
}
