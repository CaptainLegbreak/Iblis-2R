struct Functor_1410EE5D0
{
    void* vtbl;
    void (*pfn)(void*, void*, void*, void*);
    char a[0x28];
    char b[0x18];
    char c[0x28];
    void* pContext;
};

// 0x00000001410EE5D0
void sub_00000001410EE5D0(Functor_1410EE5D0* pThis)
{
    pThis->pfn(pThis->pContext, pThis->c, pThis->b, pThis->a);
}
