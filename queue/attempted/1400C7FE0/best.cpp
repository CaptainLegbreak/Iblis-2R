#include "D2Assert.h"
struct D2UnitStrc;
struct Unit2D69D0;
struct ModeState_1400C7FE0
{
    bool bLoaded;                           // 0x00
    char b01;                               // 0x01
};
struct Unit
{
    unsigned int dwUnitType;                // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x30];
    void* p040;                             // 0x040
    char pad048[0x10];
    int nSequenceMode;                      // 0x058
    char pad05C[0x78 - 0x5C];
    ModeState_1400C7FE0* pModes;             // 0x078
    char pad080[0x1BD - 0x80];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2TxtRecord_0000000140254330
{
    char pad000[0xFE];
    unsigned char nHasMode[16];             // 0x0FE
};
void sub_000000014024CFD0(Unit2D69D0*, int*, int*, int*);   // 0x000000014024CFD0
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char, unsigned);   // 0x0000000140254330
void* sub_00000001400C7B00(D2UnitStrc* pUnit, int nMode);   // 0x00000001400C7B00

inline int GetMode_1400C7FE0(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    if (pUnit->dwUnitType <= 1 && pUnit->p040)
        return pUnit->nSequenceMode;
    return pUnit->mode;
}
inline bool IsLoaded_1400C7FE0(Unit* pUnit, unsigned int nMode)
{
    return pUnit && pUnit->pModes && pUnit->pModes[nMode].bLoaded;
}
inline void SetLoaded_1400C7FE0(Unit* pUnit, unsigned int nMode)
{
    if (pUnit && pUnit->pModes)
        pUnit->pModes[nMode].bLoaded = true;
}

// Loads what a monster needs for one of its modes; 0 when it has it already.
// 0x00000001400C7FE0
int sub_00000001400C7FE0(Unit* pUnit, unsigned int nMode)
{
    int nType = !pUnit ? 6 : pUnit->dwUnitType;
    int nClassId = !pUnit ? -1 : pUnit->dwClassId;
    int nCurrent = GetMode_1400C7FE0(pUnit);
    sub_000000014024CFD0(reinterpret_cast<Unit2D69D0*>(pUnit), &nType, &nClassId, &nCurrent);
    D2TxtRecord_0000000140254330* pRecord = sub_0000000140254330(!pUnit ? 0 : pUnit->nItemsTxtVersion, nClassId);
    D2_ASSERT(pRecord);
    D2_ASSERT(pRecord->nHasMode[nMode] == 1);
    if (IsLoaded_1400C7FE0(pUnit, nMode))
        return 0;
    void* pLoaded = sub_00000001400C7B00(reinterpret_cast<D2UnitStrc*>(pUnit), nMode);
    D2_ASSERT(pLoaded);
    SetLoaded_1400C7FE0(pUnit, nMode);
    return 1;
}
