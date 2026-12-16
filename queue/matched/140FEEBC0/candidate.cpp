extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141EBB248;   // 0x0000000141EBB248
extern const char g_00000001417BA238[];   // 0x00000001417BA238

inline int GetTypeId_0000000140FEEBC0()
{
    static int s_nId = _InterlockedExchangeAdd(&g_0000000141EBB248, 1);
    return s_nId;
}

struct Object_0000000140FEEBC0
{
    const void* pVtbl;      // 0x00
    int volatile n08;       // 0x08
    int volatile n0C;       // 0x0C
    int nTypeId;            // 0x10
    char _pad14[0x04];
    int n18;                // 0x18
    void* p20;              // 0x20
    void* p28;              // 0x28
    int n30;                // 0x30
    void* p38;              // 0x38
    void* p40;              // 0x40
};

// Constructor: takes this class's type id (a thread-safe static numbered from a shared counter) and clears the members.
// 0x0000000140FEEBC0
Object_0000000140FEEBC0* sub_0000000140FEEBC0(Object_0000000140FEEBC0* pThis)
{
    int nTypeId = GetTypeId_0000000140FEEBC0();
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->nTypeId = nTypeId;
    pThis->pVtbl = g_00000001417BA238;
    pThis->n18 = 0;
    pThis->p20 = 0;
    pThis->p28 = 0;
    pThis->n30 = 0;
    pThis->p38 = 0;
    pThis->p40 = 0;
    return pThis;
}
