// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
struct Capture_14008E3D0
{
    void* pContext;
    unsigned char nFirst;
    unsigned char nSecond;
    unsigned char aTail[1];
};
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141718BE8[];   // 0x0000000141718BE8

// 0x000000014008E3D0
void** sub_000000014008E3D0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    Capture_14008E3D0* pTo = (Capture_14008E3D0*)&pWhere[1];
    const Capture_14008E3D0* pFrom = (const Capture_14008E3D0*)&pThis[1];
    pTo->pContext = pFrom->pContext;
    pTo->nFirst = pFrom->nFirst;
    pTo->nSecond = pFrom->nSecond;
    ((void*)sub_000000014006B8F0((unsigned long long*)&pWhere[3], (const unsigned long long*)&pThis[3]));
    pWhere[0] = g_0000000141718BE8;
    return pWhere;
}
