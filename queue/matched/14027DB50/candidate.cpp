#include "D2Assert.h"
struct sub_0000000140BC7BB0_Object;
struct D2UnitStateStrc { void* p0; void* p8; void* p10; void* p18; void* p20; };
struct D2UnitStrc { char unknown[0x100]; D2UnitStateStrc* pState; };
extern sub_0000000140BC7BB0_Object g_0000000141E15360; // 0x0000000141E15360
extern unsigned long long g_0000000141E153F8; // 0x0000000141E153F8
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool); // 0x0000000140BC8000
struct Unit28FCA0;
void sub_000000014028FCA0(Unit28FCA0* unit);   // 0x000000014028FCA0
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
// 0x000000014027DB50
void sub_000000014027DB50(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pState) sub_000000014028FCA0((Unit28FCA0*)pUnit);
    AcquireSRWLockExclusive(&g_0000000141E153F8);
    auto* pState = static_cast<D2UnitStateStrc*>(sub_0000000140BC8000(&g_0000000141E15360));
    ReleaseSRWLockExclusive(&g_0000000141E153F8);
    pState->p0 = nullptr;
    pState->p8 = nullptr;
    pState->p10 = nullptr;
    pState->p18 = nullptr;
    pState->p20 = nullptr;
    pUnit->pState = pState;
}
