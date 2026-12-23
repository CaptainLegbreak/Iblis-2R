// The virtual copy of a callable: base vtable, the first capture copied, the second copied by its own constructor, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179CB18[];   // 0x000000014179CB18
struct Array_140095460;
Array_140095460* sub_0000000140095460(Array_140095460* p,const Array_140095460* q);   // 0x0000000140095460

struct CopyCallable_140D156D0
{
    void** pVtbl;
    void* pFirst;
    char second[8];
};

// 0x0000000140D156D0
CopyCallable_140D156D0* sub_0000000140D156D0(const CopyCallable_140D156D0* pThis, CopyCallable_140D156D0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    sub_0000000140095460((Array_140095460*)pWhere->second, (const Array_140095460*)pThis->second);
    pWhere->pVtbl = g_000000014179CB18;
    return pWhere;
}
