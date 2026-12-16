extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141EBB248;   // 0x0000000141EBB248
extern const char g_00000001417B78A8[];   // 0x00000001417B78A8

inline int GetTypeId_0000000140FA3280()
{
    static int s_nId = _InterlockedExchangeAdd(&g_0000000141EBB248, 1);
    return s_nId;
}

struct Object_0000000140FA3280
{
    const void* pVtbl;      // 0x00
    int volatile n08;       // 0x08
    int volatile n0C;       // 0x0C
    int volatile nTypeId;          // 0x10
    char _pad14[0x04];
    void* p18;              // 0x18
    void* p20;              // 0x20
    void* p28;              // 0x28
    void* p30;              // 0x30
    void* p38;              // 0x38
};

// Constructor: takes this class's type id (a thread-safe static numbered from a shared counter) and clears the members.
// 0x0000000140FA3280
Object_0000000140FA3280* sub_0000000140FA3280(Object_0000000140FA3280* pThis)
{
    int nTypeId = GetTypeId_0000000140FA3280();
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->nTypeId = nTypeId;
    pThis->pVtbl = g_00000001417B78A8;
    pThis->p18 = 0;
    pThis->p20 = 0;
    pThis->p28 = 0;
    pThis->p30 = 0;
    pThis->p38 = 0;
    return pThis;
}
