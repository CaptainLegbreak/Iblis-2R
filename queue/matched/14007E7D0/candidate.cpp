// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
unsigned long long* Payload_1410B91F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_000000014162CE08[];   // 0x000000014162CE08

// 0x000000014007E7D0
void** sub_000000014007E7D0(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    ((void*)Payload_1410B91F0((unsigned long long*)&pWhere[1], (const unsigned long long*)&pThis[1]));
    pWhere[0] = g_000000014162CE08;
    return pWhere;
}
