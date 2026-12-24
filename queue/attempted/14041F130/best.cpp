#include "D2Assert.h"
struct D2ActiveRoomStrc;
struct Path{unsigned short fx,x,fy,y;char gap8[8];int staticX,staticY;char gap18[0x48];unsigned mask;};
struct Seed{unsigned low,high;};struct D2UnitStrc{int type;char gap4[0x24];Seed seed;char gap30[8];Path*path;};
D2ActiveRoomStrc*UNITS_GetRoom(D2UnitStrc*); // 0x140237CA0
int sub_0000000140226030(D2UnitStrc*); // 0x140226030
unsigned short sub_00000001402640B0(D2ActiveRoomStrc*,int,int,int,int); // 0x1402640B0
void sub_0000000140236B70(D2UnitStrc*,unsigned short,unsigned short); // 0x140236B70
inline int X(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticX;default:if(u->path)return u->path->x;return 0;}}
inline int Y(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->path->staticY;default:if(u->path)return u->path->y;return 0;}}
inline Path*Dynamic(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline unsigned ExportMask(Path*path){if(!path)return 0xFFFF;return path->mask;}
inline unsigned Mask(D2UnitStrc*u){return ExportMask(Dynamic(u));}
inline unsigned Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return(unsigned)n;}
// FullprimarySkillItem182 FindTargetPosition, complete owncaller46AA40 case2 proves role. Actualclassicfourinputs retained; game/skill/level genuinelyunused in fullsource. Defined Win64 address-value guard models observed seed-address-null test without null-derived C++ member arithmetic. AllknownopaqueRoom/pattern/collision/settarget APIs unchanged.
// 0x14041F130
int sub_000000014041F130(void*game_p,D2UnitStrc*u,int skill,int level_p){
    void* game = game_p;
    int level = level_p;auto room=UNITS_GetRoom(u);if(!room)return 0;int baseX=X(u),baseY=Y(u);auto address=reinterpret_cast<unsigned long long>(u)+0x28;if(!address)return 0;auto seed=reinterpret_cast<Seed*>(address);int pattern=sub_0000000140226030(u);int mask=Mask(u);for(int i=0;i<10;++i){int x=(int)((unsigned)baseX+Random(seed)%40u-20u);int y=(int)((unsigned)baseY+Random(seed)%40u-20u);if(!sub_00000001402640B0(room,x,y,pattern,mask)){sub_0000000140236B70(u,(unsigned short)x,(unsigned short)y);return 1;}}return 0;}

