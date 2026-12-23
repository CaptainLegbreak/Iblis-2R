// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
struct Record_140D336D0;
Record_140D336D0* sub_00000001409B2E50(Record_140D336D0* pDst, const Record_140D336D0* pSrc);   // 0x0000000140D336D0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179D950[];   // 0x000000014179D950

// 0x0000000140D33750
void** sub_0000000140D33750(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_00000001409B2E50((Record_140D336D0*)&pWhere[1], (const Record_140D336D0*)&pThis[1]);
    pWhere[0] = g_000000014179D950;
    return pWhere;
}
