#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct D2UnitStrc{int dwUnitType;unsigned dwClassId;char prePath[0x30];void* path;char pad[0x138];int cachedType;unsigned cachedKind;int width,height;};
int sub_0000000140237600(D2UnitStrc*); // 0x140237600
int sub_00000001402376B0(D2UnitStrc*); // 0x1402376B0
// non-original: reconstructed cached-size accessors from the observed shared refresh condition and field stores.
inline void Update(D2UnitStrc* unit){if(unit->cachedType!=unit->dwUnitType||unit->cachedKind!=unit->dwClassId){unit->cachedType=unit->dwUnitType;unit->cachedKind=unit->dwClassId;unit->width=sub_0000000140237600(unit);unit->height=sub_00000001402376B0(unit);}}
inline int Width(D2UnitStrc* unit){D2_ASSERT(unit);Update(unit);return unit->width;}

inline int X(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x10);default:if(unit->path)return *(unsigned short*)((char*)unit->path+2);return 0;}}
inline int Y(D2UnitStrc* unit){switch(unit->dwUnitType){case 2:case 4:case 5:return *(int*)((char*)unit->path+0x14);default:if(unit->path)return *(unsigned short*)((char*)unit->path+6);return 0;}}
// 0x00000001403BAE60
int sub_00000001403BAE60(D2UnitStrc* unit,int x,int y){int dx=X(unit)-x;int dy=Y(unit)-y;if(dx<0)dx=-dx;if(dy<0)dy=-dy;unsigned radius=((unsigned)Width(unit)>>1)+1;dx-=radius;dy-=radius;if(dx<0)dx=0;if(dy<0)dy=0;int distance;if(dx>dy)distance=2*dx+dy;else distance=dx+2*dy;return distance/2;}
