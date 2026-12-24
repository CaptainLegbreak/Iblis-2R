// Counterpart identified in Codex Objects.cpp: OBJECTS_InitFunction27_GooPile,0054FC50.
#include "D2Assert.h"
union D2SeedStrc { struct { unsigned int nLowSeed; unsigned int nHighSeed; }; unsigned long long lSeed; };
struct D2ObjectDataStrc { char unknown[8]; unsigned char InteractType; };
struct D2UnitStrc { int dwUnitType; char unknown[0x10-4]; D2ObjectDataStrc* pObjectData; };
struct D2ObjectRegionStrc { D2SeedStrc pSeed; };
struct D2ObjInitFnStrc { void* pGame; D2UnitStrc* pObject; void* pRoom; D2ObjectRegionStrc* pObjectregion; };
// Exact Codex helper body: returning the full64-bit seed matters to the caller's source shape.
static inline unsigned long long ITEMS_RollRandomNumberForceInline(D2SeedStrc* pSeed)
{
    unsigned long long lSeed = pSeed->nHighSeed + 0x6AC690C5ll * pSeed->nLowSeed;
    pSeed->nHighSeed = static_cast<unsigned int>(lSeed >> 32);
    pSeed->nLowSeed = static_cast<unsigned int>(lSeed);
    return lSeed;
}
// 0x0000000140323E80
void OBJECTS_InitFunction27_GooPile(D2ObjInitFnStrc* pOp)
{
    unsigned char nInteractType = 0;
    const int nRoll = static_cast<unsigned int>(ITEMS_RollRandomNumberForceInline(&pOp->pObjectregion->pSeed)) % 1000;
    if (nRoll < 333) nInteractType = 3;
    D2UnitStrc* pObject=pOp->pObject;
    D2_ASSERT(pObject);
    D2_ASSERT(pObject->dwUnitType == 2);
    pObject->pObjectData->InteractType=nInteractType;
}
