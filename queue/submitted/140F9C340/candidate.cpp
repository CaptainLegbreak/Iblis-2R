extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141EBB248;   // 0x0000000141EBB248
extern const char g_00000001417B6988[];   // 0x00000001417B6988

inline int GetTypeId_0000000140F9C340()
{
    static int s_nId = _InterlockedExchangeAdd(&g_0000000141EBB248, 1);
    return s_nId;
}

struct Object_0000000140F9C340
{
    const void* pVtbl;      // 0x00
    int volatile n08;       // 0x08
    int volatile n0C;       // 0x0C
    int nTypeId;            // 0x10
    char _pad14[0x04];
    int n18;                // 0x18
};

// Constructor: takes this class's type id (a thread-safe static numbered from a shared counter) and clears the members.
// 0x0000000140F9C340
Object_0000000140F9C340* sub_0000000140F9C340(Object_0000000140F9C340* pThis)
{
    int nTypeId = GetTypeId_0000000140F9C340();
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->n18 = 0;
    pThis->nTypeId = nTypeId;
    pThis->pVtbl = g_00000001417B6988;
    return pThis;
}
