extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern long g_0000000141EBB248;   // 0x0000000141EBB248
extern const char g_00000001417B6988[];   // 0x00000001417B6988
struct Object_140F9C340 { const void* pVtable; int n08; int n0C; int nTypeId; char aUnk14[4]; int n18; };
// 0x0000000140F9C340
Object_140F9C340* sub_0000000140F9C340(Object_140F9C340* pThis)
{
    static int s_nTypeId = _InterlockedExchangeAdd(&g_0000000141EBB248, 1);
    pThis->nTypeId = s_nTypeId;
    pThis->pVtable = g_00000001417B6988;
    pThis->n08 = 0;
    pThis->n0C = 0;
    pThis->n18 = 0;
    return pThis;
}
