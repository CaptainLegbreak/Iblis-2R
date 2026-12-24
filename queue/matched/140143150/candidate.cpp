// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
struct Array_140084A20;
Array_140084A20* sub_0000000140084A20(Array_140084A20* p,const Array_140084A20* q);   // 0x0000000140084A20
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_0000000141631948[];   // 0x0000000141631948

// 0x0000000140143150
void** sub_0000000140143150(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    sub_0000000140084A20((Array_140084A20*)&pWhere[1], (const Array_140084A20*)&pThis[1]);
    pWhere[0] = g_0000000141631948;
    return pWhere;
}
