// The virtual copy of a callable whose capture is an object: default-constructs it in place, then assigns it from the source.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0AC0[];   // 0x00000001417E0AC0
extern void* g_00000001417BD6E0[];   // 0x00000001417BD6E0

struct Object_00000001410F5100
{
    void** volatile pVtbl;                  // 0x00
    unsigned long long n08;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
    unsigned long long n28;
    unsigned int n30;
    unsigned long long n38;
};

void sub_00000001412227F0(Object_00000001410F5100* pThis, const Object_00000001410F5100* pOther);   // 0x00000001412227F0

struct Callable_00000001410F5100
{
    void** volatile pVtbl;
    Object_00000001410F5100 tObject;        // 0x08
};

// 0x00000001410F5100
Callable_00000001410F5100* sub_00000001410F5100(const Callable_00000001410F5100* pThis, Callable_00000001410F5100* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    Object_00000001410F5100* pObject = &pWhere->tObject;
    pObject->pVtbl = g_00000001417E0AC0;
    pObject->n08 = 0;
    pObject->n20 = 0;
    pObject->n28 = 0;
    pObject->n30 = 0;
    pObject->n10 = 0;
    pObject->n18 = 0;
    pObject->n38 = 0;
    sub_00000001412227F0(pObject, &pThis->tObject);
    pWhere->pVtbl = g_00000001417BD6E0;
    return pWhere;
}
