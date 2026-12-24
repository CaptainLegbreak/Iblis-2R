// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
unsigned long long* sub_0000000140940200(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014092A4E0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern char g_0000000141673698[];   // 0x0000000141673698

// 0x000000014092A600
void** sub_000000014092A600(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    sub_0000000140940200((unsigned long long*)&pWhere[1], (const unsigned long long*)&pThis[1]);
    pWhere[0] = g_0000000141673698;
    return pWhere;
}
