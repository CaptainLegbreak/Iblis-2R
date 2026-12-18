// D2Client BVT (ProcessGameSystemsBVT.cpp): asserts the unit 0x142A98C70 is in the roster. Written from the
// disassembly.
#include "D2Assert.h"

struct D2UnitStrc;

int sub_000000014013AC40_IsInRoster(D2UnitStrc* pUnit);   // 0x000000014013AC40
extern D2UnitStrc* g_0000000142A98C70;   // 0x0000000142A98C70

// The original takes one parameter it does not use (its local sits in rdx's home slot).
// 0x000000014025A410
void sub_000000014025A410(void* pUnused)
{
#line 624 "D2Client\\src\\Game\\BVT\\ProcessGameSystemsBVT.cpp"
    D2_ASSERT(sub_000000014013AC40_IsInRoster(g_0000000142A98C70));
}
