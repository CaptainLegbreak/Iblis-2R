#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Room_1402AB0A0;
struct D2DynamicPathStrc { unsigned short unknown0; unsigned short nX; unsigned short unknown4; unsigned short nY; char unknown[0x20-8]; D2ActiveRoomStrc* pRoom; };
struct D2StaticPathStrc { D2ActiveRoomStrc* pRoom; char unknown[8]; int nX; int nY; };
struct D2UnitStrc { int dwUnitType; char unknown[0x38-4]; union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; }; char gap[0x124-0x40]; unsigned int dwFlags; };
// PATH_GetX/YPosition from Codex Path.cpp (006488C0/00648900), inlined by LTCG.
inline int PATH_GetXPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nX; }
inline int PATH_GetYPosition(D2DynamicPathStrc* pPath) { D2_ASSERT(pPath); return pPath->nY; }
// Coordinate accessors from Codex Units.cpp, preserving their original branches.
inline int UNITS_GetX(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nX; default: if (pUnit->pDynamicPath) return PATH_GetXPosition(pUnit->pDynamicPath); return 0; } }
inline int UNITS_GetY(D2UnitStrc* pUnit) { switch(pUnit->dwUnitType) { case 2: case 4: case 5: return pUnit->pStaticPath->nY; default: if (pUnit->pDynamicPath) return PATH_GetYPosition(pUnit->pDynamicPath); return 0; } }

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
void sub_00000001402AC920(D2ActiveRoomStrc*,int,int,unsigned int); // 0x00000001402AC920
inline void UNITS_ClearFlags(D2UnitStrc* p,unsigned int flags){if(p)p->dwFlags&=~flags;}
// non-original: null-room wrapper expresses the observed collision guard while retaining argument evaluation.
inline void ResetCollision_140475CC0(D2ActiveRoomStrc* room,int x,int y){if(room)sub_00000001402AC920(room,x,y,0x1000);}
// 0x0000000140475CC0
int sub_0000000140475CC0(void* pGame,D2UnitStrc* pUnit,int nSkillId,int nSkillLevel){UNITS_ClearFlags(pUnit,14);ResetCollision_140475CC0(UNITS_GetRoom(pUnit),UNITS_GetX(pUnit),UNITS_GetY(pUnit));return 1;}
