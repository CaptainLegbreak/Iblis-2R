// The virtual copy of a callable: base vtable, the first capture copied, the second copied by its own constructor, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AF560[];   // 0x00000001416AF560
struct Array_140084A20;
Array_140084A20* sub_0000000140084A20(Array_140084A20* p,const Array_140084A20* q);   // 0x0000000140084A20

struct CopyCallable_140C92C70
{
    void** pVtbl;
    void* pFirst;
    char second[8];
};

// 0x0000000140C92C70
CopyCallable_140C92C70* sub_0000000140C92C70(const CopyCallable_140C92C70* pThis, CopyCallable_140C92C70* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pFirst = pThis->pFirst;
    sub_0000000140084A20((Array_140084A20*)pWhere->second, (const Array_140084A20*)pThis->second);
    pWhere->pVtbl = g_00000001416AF560;
    return pWhere;
}
