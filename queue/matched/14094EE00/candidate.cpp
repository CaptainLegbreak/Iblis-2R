// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
void String_1402A5050(void* pTo, void* pFrom);   // 0x00000001402A5050
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014175E270[];   // 0x000000014175E270

// 0x000000014094EE00
void** sub_000000014094EE00(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    String_1402A5050(&pWhere[1], &pThis[1]);
    pWhere[0] = (char*)g_000000014175E270;
    return pWhere;
}
