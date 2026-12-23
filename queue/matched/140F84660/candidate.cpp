extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern long volatile g_0000000141EBB248;   // 0x0000000141EBB248
extern const char g_00000001417B3860[];   // 0x00000001417B3860

struct Store_140FCB000
{
    unsigned char aUnknown00[0x30];
    unsigned char aItems[1];
};

extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90

struct Object_140F84660
{
    const void* pVtbl;
    volatile int n08;
    int n0C;
    long nTypeId;
    void* p18;
    void* p20;
    Store_140FCB000* p28;
    Store_140FCB000* p30;
};

// 0x0000000140F84660
Object_140F84660* sub_0000000140F84660(Object_140F84660* pThis)
{
    static long s_nTypeId = _InterlockedExchangeAdd((volatile long*)&g_0000000141EBB248, 1);
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->nTypeId = s_nTypeId;
    pThis->p18 = nullptr;
    pThis->p20 = nullptr;
    pThis->pVtbl = g_00000001417B3860;
    pThis->p28 = &g_0000000142091C90;
    pThis->p30 = &g_0000000142091C90;
    return pThis;
}
