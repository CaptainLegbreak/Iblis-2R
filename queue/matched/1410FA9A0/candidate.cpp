extern "C" char _InterlockedExchange8(volatile char* pTarget, char nValue);
#pragma intrinsic(_InterlockedExchange8)
struct Obj_1410FA9A0 { char pad[0x50]; volatile char bSignaled; char pad51[3]; int nCount; };

// 0x00000001410FA9A0
void sub_00000001410FA9A0(Obj_1410FA9A0* pThis, void* pA, void* pB, int bIncrement)
{
    if (bIncrement)
        ++pThis->nCount;
    else
        _InterlockedExchange8(&pThis->bSignaled, 1);
}
