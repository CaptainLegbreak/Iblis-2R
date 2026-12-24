extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141DCBE74;   // 0x0000000141DCBE74
extern const char g_00000001416C5D18[];   // 0x00000001416C5D18

inline int GetTypeId_0000000140EF5BA0()
{
    static int s_nId = _InterlockedExchangeAdd(&g_0000000141DCBE74, 1);
    return s_nId;
}

struct Object_0000000140EF5BA0
{
    const void* pVtbl;      // 0x00
    int volatile n08;       // 0x08
    int volatile n0C;       // 0x0C
    int nTypeId;            // 0x10
    char _pad14[0x04];
    void* p18;              // 0x18
    void* p20;              // 0x20
};

// Constructor: takes this class's type id (a thread-safe static numbered from a shared counter) and clears the members.
// 0x0000000140EF5BA0
Object_0000000140EF5BA0* sub_0000000140EF5BA0(Object_0000000140EF5BA0* pThis)
{
    int nTypeId = GetTypeId_0000000140EF5BA0();
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->p18 = 0;
    pThis->p20 = 0;
    pThis->nTypeId = nTypeId;
    pThis->pVtbl = g_00000001416C5D18;
    return pThis;
}
