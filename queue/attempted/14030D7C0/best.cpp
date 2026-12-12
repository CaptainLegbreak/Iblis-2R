#include "D2Assert.h"

struct Handle_14030D7C0
{
    void* pValue;

    Handle_14030D7C0(void* pNewValue) : pValue(pNewValue) {}
};

struct Unit_14030D7C0
{
    char pad0[0xD8];
    void* pOwner;   // 0xD8
};

void* sub_0000000140377340(void* pOwner, Unit_14030D7C0* pUnit);   // 0x0000000140377340

struct Lookup_14030D7C0
{
    Handle_14030D7C0 Get(Unit_14030D7C0* pUnit);
};

// 0x000000014030D7C0
Handle_14030D7C0 Lookup_14030D7C0::Get(Unit_14030D7C0* pUnit)
{
    D2_ASSERT(pUnit);
    return Handle_14030D7C0(sub_0000000140377340(pUnit->pOwner, pUnit));
}
