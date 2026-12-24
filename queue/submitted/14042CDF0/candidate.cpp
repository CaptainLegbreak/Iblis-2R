#include <algorithm>
#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_1402AB0A0;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType;char pad04[0xc];struct MonsterData* monster;char unknown[0x38-0x18]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x40]; unsigned int dwFlags; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }
struct AI {char pad00[0x20];int pathOverride,velocityOverride;unsigned char distance;};
struct MonsterData {char pad00[0x40];AI* ai;};
inline AI* GetAI(D2UnitStrc* unit){if(!unit||unit->dwUnitType!=1)return nullptr;MonsterData* const& data=unit->monster;if(data)return data->ai;return nullptr;}
int sub_000000014042CC10(void*,void*,int,int,unsigned char,int,short); // 0x000000014042CC10
inline void SetVelocityParams(AI* ai,int path,int velocity,unsigned char distance){if(path)ai->pathOverride=path;if(velocity)ai->velocityOverride=velocity;if(distance){if(distance>=78)distance=77;ai->distance=distance;}}
// 0x000000014042CDF0
int sub_000000014042CDF0(void* game, D2UnitStrc* unit, D2UnitStrc* target, unsigned char distance, int flag)
{
    if (!unit || !target)
        return 0;
    if (distance > 5)
        SetVelocityParams(GetAI(unit), 0, 0, distance);
    short mask = flag ? 4 : 0;
    int y = UNITS_GetY(target);
    int x = UNITS_GetX(target);
    return sub_000000014042CC10(game, unit, x, y, distance, 1, mask);
}
