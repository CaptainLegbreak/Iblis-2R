struct sub_00000001405533A0_Object;
void Payload_1402A5F60(sub_00000001405533A0_Object* pObject, const sub_00000001405533A0_Object* pSource);   // 0x0000000140111C30
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014173C730[];   // 0x000000014173C730

struct sub_0000000140642FF0_Callable
{
    void** volatile pVtbl;   // Preserve both compiler-generated vtable stores.
};

// 0x0000000140642FF0
sub_0000000140642FF0_Callable* sub_0000000140642FF0(const sub_0000000140642FF0_Callable* pThis, sub_0000000140642FF0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    Payload_1402A5F60(reinterpret_cast<sub_00000001405533A0_Object*>(pWhere + 1), reinterpret_cast<const sub_00000001405533A0_Object*>(pThis + 1));
    pWhere->pVtbl = g_000000014173C730;
    return pWhere;
}
