
## 2r-lanes0709-esk (esk), 2026-12-16 20:02:47

231B body, onlythree differing bytes: mondata tempRAX versus originalRDX on loadunit+10/test; then both load AI pointerRDX at+40, clamp and all remaining body exact. Direct ternary/std::min clamp230B branch differs; real CodexMONSTERMODE_SetVelocityParams005A6260 full helper with zero path/velocity args recovers originalCMOV+231B. Real positive-form MONSTERMODE_GetAiParamFromUnit005A6190 null/type/mondata gate recoversbranchlayout. Early-return inverse getter231B18diff; positive3diff. constref to mondata field inert. Actual UNITS PATH assert-getters make coordinate prefix exact. Third mask bool/flag gives SBBBXmask4. Do not invent volatile or change AI getter's pointer width. Fullsource below.

```cpp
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
inline AI* GetAI(D2UnitStrc* unit){if(unit&&unit->dwUnitType==1){MonsterData* const& data=unit->monster;if(data)return data->ai;}return nullptr;}
int sub_000000014042CC10(void*,D2UnitStrc*,unsigned,unsigned,unsigned char,int,unsigned short); // 0x000000014042CC10
inline void SetVelocityParams(AI* ai,int path,int velocity,unsigned char distance){if(path)ai->pathOverride=path;if(velocity)ai->velocityOverride=velocity;if(distance){if(distance>=78)distance=77;ai->distance=distance;}}
// 0x000000014042CD00
int sub_000000014042CD00(void* game,D2UnitStrc* unit,D2UnitStrc* target,unsigned char distance,int flag){if(!unit||!target)return 0;if(distance>5){SetVelocityParams(GetAI(unit),0,0,distance);}unsigned short mask=flag?4:0;unsigned y=UNITS_GetY(target);unsigned x=UNITS_GetX(target);return sub_000000014042CC10(game,unit,x,y,distance,0,mask);}

```
