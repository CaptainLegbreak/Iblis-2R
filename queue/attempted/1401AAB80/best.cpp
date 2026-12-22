struct D2ActiveRoomStrc;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; };

struct D2UnkGlobal141E11688
{
    char pad00[0x68];
    int nCastId;                            // 0x68
};
extern D2UnkGlobal141E11688* g_0000000141E11688;   // 0x0000000141E11688

D2UnitStrc* sub_0000000140132740(D2UnitStrc* pUnit, int nMissile, int nX, int nY, int nSkill, int nLevel, int nCastId, int nInput8, int nInput9); // 0x0000000140132740
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

inline int UNITS_GetX(D2UnitStrc* pUnit) { switch (pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return pUnit->pDynamicPath->nX; return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch (pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return pUnit->pDynamicPath->nY; return 0; } }

inline unsigned NextCastId_1401AAB80(D2UnkGlobal141E11688* pGlobal)
{
    if (!pGlobal)
        return ~0u;
    unsigned nOld = pGlobal->nCastId;
    unsigned nNext = nOld == 0x7ffffffeu ? 1 : nOld + 1;
    pGlobal->nCastId = nNext;
    return nNext;
}

// Client effect: launches missiles 0x75 and 0x221 at the unit's position under one new cast id, then plays sound 0x99A
// on the unit.
// 0x00000001401AAB80
void sub_00000001401AAB80(D2UnitStrc* pUnit)
{
    int nX = UNITS_GetX(pUnit);
    int nY = UNITS_GetY(pUnit);
    int nCastId = NextCastId_1401AAB80(g_0000000141E11688);
    sub_0000000140132740(pUnit, 0x75, nX, nY, 0, 1, nCastId, 0, 0);
    sub_0000000140132740(pUnit, 0x221, nX, nY, 0, 1, nCastId, 0, 0);
    sub_000000014010F530(0x99A, pUnit, nullptr, nullptr, false);
}
