#include "D2Assert.h"
using Size=unsigned long long;
struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct Path{unsigned short unused,x,unused4,y;};struct StaticPath{char before[0x10];int x,y;};
struct D2UnitStrc{int type;char gap04[0x38-4];union{Path*path;StaticPath*staticPath;};char before[0x88-0x40];StatList*stats;char gap[0x1BD-0x90];unsigned char version;};
struct D2GameStrc{char before[0x106];unsigned char version;char gap[0x16C-0x107];unsigned contextCounter;};
Record_1400DD5D0*sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
void sub_0000000140368B50(D2GameStrc*,D2UnitStrc*,D2UnitStrc*,int,int,int,int,int); // 0x0000000140368B50
struct Missile{char gap[0x38];unsigned char velocity;};
struct D2DataTablesStrc{char before[0x1158];Missile*missiles;Size count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141D259C0
inline int Value(unsigned char v,StatList*s,int stat){if(!s)return 0;auto r=sub_00000001400DD5D0(v,stat);if(!r)return 0;return GetTotal(s,stat<<16,reinterpret_cast<StatRecord*>(r));}
inline int Level(D2UnitStrc*u){if(!u)return 0;return Value(u->version,u->stats,12);}
inline int Velocity(unsigned char v){D2_ASSERT(v>=1&&v<=3);auto t=g_aDataTables[v].pDataTables;if(t->count<=119)return 0;return reinterpret_cast<unsigned char*>(t->missiles)[119*0x1CC+0xC0];}
// Proven actual unsigned context counter boundary from exactColdDamage3C7300.
inline unsigned NextContext(D2GameStrc*g){if(!g)return~0u;unsigned old=g->contextCounter;unsigned next=old==0x7ffffffeu?1:old+1;g->contextCounter=next;return next;}
inline const int& Max(const int&a,const int&b){return a<b?b:a;}

// The parameter is a small class of its own: that decides which register it is kept in.
struct ValueArg_1403DC7B0
{
    int nValue;
    ValueArg_1403DC7B0(int nValueIn) : nValue(nValueIn) {}
};

D2UnitStrc* sub_0000000140363A40(D2GameStrc*,ValueArg_1403DC7B0,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140363A40
// iblis: differs the argument is passed as a small class
inline int GetX(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->x;default:if(u->path)return u->path->x;return 0;}}
inline int GetY(D2UnitStrc*u){switch(u->type){case 2:case 4:case 5:return u->staticPath->y;default:if(u->path)return u->path->y;return 0;}}
// Complete primary MonsterUnique1932, actual modern eleven-slot offset ABI from matchedThrow/Cold packets.
// 0x00000001403DC7B0
void sub_00000001403DC7B0(D2GameStrc*g,D2UnitStrc*u,int mod,int unique){int level=Max(1,Level(u));unsigned context=NextContext(g);sub_0000000140363A40(g,155,u,0,level,context,0,0,GetX(u),GetY(u),1);}

