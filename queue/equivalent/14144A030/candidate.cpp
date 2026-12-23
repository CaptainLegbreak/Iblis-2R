// 0x000000014144A030  move constructor: vtable, then three pointers taken from the source

extern void* g_0000000141814868[];   // 0x0000000141814868

struct sub_000000014144A030_Object
{
    void** pVtbl;   // 0x00
    void* pFirst;   // 0x08
    void* pLast;    // 0x10
    void* pEnd;     // 0x18
};

// 0x000000014144A030
sub_000000014144A030_Object* sub_000000014144A030(sub_000000014144A030_Object* pThis, sub_000000014144A030_Object* pOther)
{
    pThis->pVtbl = g_0000000141814868;
    void* pFirst = pOther->pFirst;
    void* pEnd = pOther->pEnd;
    void* pLast = pOther->pLast;
    pOther->pEnd = nullptr;
    pOther->pLast = nullptr;
    pOther->pFirst = nullptr;
    pThis->pFirst = pFirst;
    pThis->pLast = pLast;
    pThis->pEnd = pEnd;
    return pThis;
}
