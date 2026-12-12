// The virtual copy of a one-pointer callable: base vtable, captured value, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141795520[];   // 0x0000000141795520

struct Callable
{
    void** pVtbl;
    void* pCapture;
};

// 0x0000000140CBE0C0
Callable* sub_0000000140CBE0C0(const Callable* pThis, Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pCapture = pThis->pCapture;
    pWhere->pVtbl = g_0000000141795520;
    return pWhere;
}
