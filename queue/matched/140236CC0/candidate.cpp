#include "D2Assert.h"
struct sub_0000000140B4D810_Object;
struct D2UnitStateStrc { void* p0; void* p8; void* p10; void* p18; void* p20; };
struct D2UnitStrc { char unknown[0x100]; D2UnitStateStrc* pState; };
extern sub_0000000140B4D810_Object g_0000000141D260E0; // 0x0000000141D260E0
extern unsigned long long g_0000000141D26178; // 0x0000000141D26178
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool); // 0x0000000140B4DC60
struct Unit28FCA0;
void sub_0000000140248C90(Unit28FCA0* unit);   // 0x0000000140248C90
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
// 0x0000000140236CC0
void sub_0000000140236CC0(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    if (pUnit->pState) sub_0000000140248C90((Unit28FCA0*)pUnit);
    AcquireSRWLockExclusive(&g_0000000141D26178);
    auto* pState = static_cast<D2UnitStateStrc*>(sub_0000000140B4DC60(&g_0000000141D260E0));
    ReleaseSRWLockExclusive(&g_0000000141D26178);
    pState->p0 = nullptr;
    pState->p8 = nullptr;
    pState->p10 = nullptr;
    pState->p18 = nullptr;
    pState->p20 = nullptr;
    pUnit->pState = pState;
}
