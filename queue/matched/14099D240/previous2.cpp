// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
unsigned long long* sub_00000001409B2E50(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014099D120
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_0000000141761718[];   // 0x0000000141760880

// 0x000000014099D240
void** sub_000000014099D240(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_00000001409B2E50((unsigned long long*)&pWhere[1], (const unsigned long long*)&pThis[1]);
    pWhere[0] = g_0000000141761718;
    return pWhere;
}
