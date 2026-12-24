// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
struct Capture_14007EBF0
{
    void* pContext;
    unsigned char nFirst;
    unsigned char nSecond;
    unsigned char aTail[1];
};
unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162CCE0[];   // 0x000000014162CCE0

// 0x000000014007EBF0
void** sub_000000014007EBF0(void** pThis, void** pWhere)
{
    pWhere[0] = g_000000014162B7F8;
    Capture_14007EBF0* pTo = (Capture_14007EBF0*)&pWhere[1];
    const Capture_14007EBF0* pFrom = (const Capture_14007EBF0*)&pThis[1];
    pTo->pContext = pFrom->pContext;
    pTo->nFirst = pFrom->nFirst;
    pTo->nSecond = pFrom->nSecond;
    ((void*)sub_00000001400660D0((unsigned long long*)&pWhere[3], (const unsigned long long*)&pThis[3]));
    pWhere[0] = g_000000014162CCE0;
    return pWhere;
}
