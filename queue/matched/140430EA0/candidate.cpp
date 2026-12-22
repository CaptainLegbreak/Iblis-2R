#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_1402AB0A0;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x50]; unsigned int dwFlags; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
extern char g_0000000141D29910[1]; // 0x0000000141D29910
int sub_0000000140430A30(void* pGame, void* pSource, int nX, int nY, void* pUnknown, int nSkill, int nSize, void* pTable, unsigned short nArg); // 0x0000000140430A30
// Runs the skill 0x154 handler at the unit's position; returns 0 for any other skill or without a unit.
// 0x0000000140430EA0
int sub_0000000140430EA0(void* pGame, void* pSource, void* pUnused3, void* pUnused4, D2UnitStrc* pUnit, int nSkill, unsigned short nArg)
{
    int nResult = 0;
    if (nSkill == 0x154)
    {
        if (!pUnit)
            return 0;
        int nX = UNITS_GetX(pUnit);
        nResult = sub_0000000140430A30(pGame, pSource, nX, UNITS_GetY(pUnit), pSource, 0x154, 8, g_0000000141D29910, nArg);
    }
    return nResult;
}
