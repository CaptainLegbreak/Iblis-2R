extern "C" char _InterlockedExchange8(volatile char* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)
struct Obj_141076600 { char pad[0x50]; volatile char bSignaled; char pad51[3]; int nCount; };

// 0x0000000141076600
void sub_0000000141076600(Obj_141076600* pThis, void* pA, void* pB, int bIncrement)
{
    if (bIncrement)
        ++pThis->nCount;
    else
        _InterlockedExchange8(&pThis->bSignaled, 1);
}
