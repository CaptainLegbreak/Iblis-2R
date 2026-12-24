// The virtual copy of a callable whose capture is an object: default-constructs it in place, then assigns it from the source.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F33E0[];   // 0x00000001416F33E0
extern void* g_00000001416D0390[];   // 0x00000001416D0390

struct Message_000000014119DF80
{
    void MergeFrom(const Message_000000014119DF80& from);   // 0x000000014119DF80
    void** volatile pVtbl;                  // 0x00
    unsigned long long n08;
    unsigned long long n10;
    unsigned long long n18;
    unsigned long long n20;
    unsigned long long n28;
    unsigned int n30;
    unsigned long long n38;
};


struct Callable_0000000141070DC0
{
    void** volatile pVtbl;
    Message_000000014119DF80 tObject;        // 0x08
};

// 0x0000000141070DC0
Callable_0000000141070DC0* sub_0000000141070DC0(const Callable_0000000141070DC0* pThis, Callable_0000000141070DC0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Message_000000014119DF80* pObject = &pWhere->tObject;
    pObject->pVtbl = g_00000001416F33E0;
    pObject->n08 = 0;
    pObject->n20 = 0;
    pObject->n28 = 0;
    pObject->n30 = 0;
    pObject->n10 = 0;
    pObject->n18 = 0;
    pObject->n38 = 0;
    pObject->MergeFrom(*(const Message_000000014119DF80*)(&pThis->tObject));
    pWhere->pVtbl = g_00000001416D0390;
    return pWhere;
}
