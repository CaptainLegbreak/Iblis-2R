// 0x000000014045C470: hireling gear components: the armour tier row (level capped at 10) sets the body
// components, the weapon table (or a random 0..3) sets both hand slots, then the monster's gfx is marked dirty.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"

#pragma pack(push,4)
union Seed{struct{unsigned low,high;};unsigned long long value;};
struct MonsterGfx{char gap0[0x44];unsigned long long nDirty;};
struct MonsterData{void*pMonStats;unsigned char nComponent[16];char gap18[0x20];MonsterGfx*pGfx;};
struct D2UnitStrc{int type;unsigned cls,id;int mode;MonsterData*monsterData;char gap18[0x10];Seed seed;};
#pragma pack(pop)

struct HirelingGear{unsigned char nComp[9];};
extern const HirelingGear g_000000014164E3F0[11];   // 0x000000014164E3F0
extern const int g_000000014164E3B0[13];   // 0x000000014164E3B0

inline Seed*GetSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
inline unsigned RandomSeed(Seed*seed){const unsigned long long n=seed->high+0x6AC690C5ull*seed->low;seed->high=unsigned(n>>32);seed->low=unsigned(n);return unsigned(n);}

inline void SetComponent(D2UnitStrc*u,int n,unsigned char v){if(u&&u->type==1&&u->monsterData)u->monsterData->nComponent[n]=v;}

// 0x000000014045C470
void sub_000000014045C470(D2UnitStrc*pSeedUnit,D2UnitStrc*pUnit,int nWeapon,int nLevel,int bShield,int bWeapon)
{
    if(nLevel>10)nLevel=10;
    SetComponent(pUnit,0,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[0]);
    SetComponent(pUnit,1,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[2]);
    SetComponent(pUnit,8,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[3]);
    SetComponent(pUnit,9,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[4]);
    SetComponent(pUnit,2,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[5]);
    SetComponent(pUnit,3,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[6]);
    SetComponent(pUnit,4,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[7]);
    if(bShield)SetComponent(pUnit,7,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[1]);
    if(bWeapon)
    {
        int c;
        if((unsigned)nWeapon>12||(c=g_000000014164E3B0[nWeapon])==-1)c=RandomSeed(GetSeed(pSeedUnit))&3;
        // non-original: compiler barrier, keeps the original order of the statements around it
        _ReadWriteBarrier();
        { auto t_2349 = (unsigned char)c; for(int i=11;i<=12;++i)SetComponent(pUnit, i, t_2349); }
        if(pUnit&&pUnit->type==1&&pUnit->monsterData&&pUnit->monsterData->pGfx)pUnit->monsterData->pGfx->nDirty=1;
    }
    else SetComponent(pUnit,5,*(volatile const unsigned char*)&g_000000014164E3F0[nLevel].nComp[8]);
}
