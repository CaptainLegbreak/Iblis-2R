struct D2ActiveRoomStrc;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; };

struct Settings_077F30
{
    char pad00[0x68];
    int nSkillUseCounter;                            // 0x68
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448

D2UnitStrc* sub_00000001401111A0(D2UnitStrc* pUnit, int nMissile, int nX, int nY, int nSkill, int nLevel, int nSkillUseCounter, int nInput8, int nInput9); // 0x00000001401111A0
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

inline int UNITS_GetX(D2UnitStrc* pUnit) { switch (pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return pUnit->pDynamicPath->nX; return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch (pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return pUnit->pDynamicPath->nY; return 0; } }

// non-original: the pointer in a class of its own decides where it is loaded
inline unsigned int NextCastId_14016D240(Settings_077F30* pGlobal)
{
    struct
    {
        Settings_077F30* p;
    } tGame;
    tGame.p = pGlobal;
    if (!tGame.p)
        return 0xFFFFFFFF;
    const int nSkillUseCounter = tGame.p->nSkillUseCounter == 0x7FFFFFFE ? 1 : tGame.p->nSkillUseCounter + 1;
    tGame.p->nSkillUseCounter = nSkillUseCounter;
    return nSkillUseCounter;
}

// Client effect: launches missiles 0x75 and 0x221 at the unit's position under one new cast id, then plays sound 0x99A
// on the unit.
// 0x000000014016D240
void sub_000000014016D240(D2UnitStrc* pUnit)
{
    int nX = UNITS_GetX(pUnit);
    int nY = UNITS_GetY(pUnit);
    int nSkillUseCounter = NextCastId_14016D240(g_0000000141D22448);
    sub_00000001401111A0(pUnit, 0x75, nX, nY, 0, 1, nSkillUseCounter, 0, 0);
    sub_00000001401111A0(pUnit, 0x221, nX, nY, 0, 1, nSkillUseCounter, 0, 0);
    SOUNDINST_PlaySound(0x99A, pUnit, nullptr, nullptr, false);
}
