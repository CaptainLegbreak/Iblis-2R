#include "D2Assert.h"
// Actual matched unit-style helper; private full body exposes genuine preserved registers.
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340*,Unit_140377340*);
// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}



struct Record{char u0[0x32];short base;char u34[0x68];short shots[3];};
struct Path{char u0[0x10];unsigned short targetX,targetY;char u14[0x5c];Unit_140377340*target;int targetType,targetId;};
struct Unit:Unit_140377340{char u18[0x10];unsigned seed,high;char u30[8];Path*path;char u40[0xec];int context;char u130[0x8d];unsigned char version;};
struct Game:Defaults_140377340{};
struct Tables{char u0[0xf98];int monsters;};struct Slot{Tables*t;void*unused;};
extern Slot g_aDataTables[4]; // 0x0000000141D259C0
// iblis: differs actual16Bbank slots and DWORD monsterscountF98, same physicaltable.
Record* GetMon(unsigned char,int); // 0x00000001400670E0
// iblis: differs actualmonstats recordprefix Base32/AiParam2at9C, samecanonicalpointer.
void Validate(Game*,Unit*); // 0x000000014032D070
// iblis: differs actualsource-known Game/Unit aliases, both realformals preserved.
Unit* CreateAt(Game*,int,Unit*,int,int,int,int,int,int,int,int); // 0x0000000140363A40
// iblis: differs same source-known physical unit/game pointers, complete11moderninputs includingcontext6th.
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->monsters;}
inline int Base(Unit*u){if(u&&u->nType==1){int id=*reinterpret_cast<int*>(reinterpret_cast<char*>(u)+4);auto row=GetMon(u->version,id);if(row)return row->base;return id;}return -1;}
inline Path* UnitPath(Unit*u){D2_ASSERT(u);D2_ASSERT(u->nType!=5);return u->path;}
inline Unit* Target(Game*g,Unit*u){Validate(g,u);auto p=UnitPath(u);if(!p)return nullptr;auto word=(unsigned long long)p->target;return (Unit*)(word!=(unsigned long long)u?word:0);}
// non-original known Win64 identity view of true nullable/self-target predicate, independentlywhole-targetvalidated3B4750.
inline int X(Unit*u){switch(u->nType){case 2:case 4:case 5:return *reinterpret_cast<int*>(reinterpret_cast<char*>(u->path)+0x10);default:if(auto p=u->path)return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(p)+2);return 0;}}
inline int Y(Unit*u){switch(u->nType){case 2:case 4:case 5:return *reinterpret_cast<int*>(reinterpret_cast<char*>(u->path)+0x14);default:if(auto p=u->path)return *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(p)+6);return 0;}}
inline void TargetCoords(Unit*t,Path*p,int*x,int*y){if(!t){*x=p->targetX;*y=p->targetY;}else{*x=X(t);*y=Y(t);}}
inline void SetTarget(Path*p,Unit*t){p->target=t;if(t){p->targetType=t->nType;p->targetId=*reinterpret_cast<int*>(reinterpret_cast<char*>(t)+8);}}
inline void TargetPosition(Path*p,int x,int y){p->targetX=x;p->targetY=y;p->target=nullptr;}
struct Seed{unsigned low,high;};
inline unsigned long long Random(Seed*s){unsigned long long n=0x6ac690c5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return n;}
// Full primary MonsterMode850 FireMissileVolley; current identity established wholeflow, NOT CreateMonsterMissile745 falselead. Actual11slotCreateAt includes genuinecontext6th. Source-only draft until normalownership grant.
// 0x140388FD0
void MONSTERMODE_FireMissileVolley(Game*g,Unit*u,int missile){if(!u)return;if(u->nType!=1)return;int id=Base(u);if(id<0||id>=Count(g->nSecond)||id!=63)return;Path*p=UnitPath(u);Unit*t=Target(g,u);int x,y;TargetCoords(t,p,&x,&y);int dx=5,dy=5;SetTarget(p,nullptr);Seed seed={0x53454953u,*reinterpret_cast<unsigned*>(reinterpret_cast<char*>(u)+8)};auto row=GetMon(g->nSecond,*reinterpret_cast<int*>(reinterpret_cast<char*>(u)+4));auto style=sub_0000000140377340(g,u);for(int count=row->shots[style.nFirst];count>0;--count){if((unsigned)Random(&seed)&1)dx=-dx;if((unsigned)Random(&seed)&1)dy=-dy;TargetPosition(p,dx+x,dy+y);CreateAt(g,missile,u,0,1,u->context,0,0,0,0,0);}SetTarget(p,t);}
