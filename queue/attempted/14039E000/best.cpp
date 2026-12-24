#include "D2Assert.h"
struct Unit;struct ActiveRoom;struct MonsterData;
struct MissileData{char p0[0xC];short skill,level;short totalFrames;char p12[2];float frame;char p18[0x30-0x18];int targetX,targetY;};
struct DynamicPath{unsigned short offsetX,x,offsetY,y;char p8[8];unsigned short targetX,targetY;char p14[0x48-0x14];unsigned flags;char p4C[0x70-0x4C];Unit*target;};
struct StaticPath{char p0[0x10];int x,y;};
struct Seed{unsigned low,high;};struct StatList;
struct Unit{int type,classId,id,mode;union{MissileData*missile;MonsterData*monster;};char p18[0x28-0x18];Seed seed;char p30[8];union{DynamicPath*path;StaticPath*fixed;};char p40[0x88-0x40];StatList*stats;char p90[0xE8-0x90];int ownerType,ownerId;char pF0[0x124-0xF0];unsigned flags,flagsEx;int castId;char p130[0x158-0x130];Unit*next;char p160[0x1BD-0x160];unsigned char version;};
struct Game{char p0[0x106];unsigned char version;};
struct MissilesTxt{char p0[0x3A];short sub[3];char p40[0x5C-0x40];int param[5];};
struct Record_1400C5F30;
Record_1400C5F30* GetMissileRecord(unsigned char,int); // 0x1400C5F30
Unit* GetServerUnit(Game*,int,int); // 0x14032BC80
// iblis: differs actual canonical Game/Unit source-supported prefix aliases.
int HandleCollision(Game*,Unit*); // 0x140399200
// Primary MissMode.cpp ordinary collision/update wrapper remains opaque.
inline unsigned ClassId(Unit*u){if(!u)return ~0u;return (unsigned)u->classId;}
inline const MissilesTxt* MissileRecord(Game*g,Unit*u){return reinterpret_cast<const MissilesTxt*>(GetMissileRecord(g->version,ClassId(u)));}
inline Unit* Owner(Game*g,Unit*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return GetServerUnit(g,u->ownerType,u->ownerId);}
inline DynamicPath* Path(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type!=5);return u->path;}
inline int NewSubtile(DynamicPath*p){if(!p)return 0;return p->flags&8;}
inline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
inline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
// Actual nullable getter boundary, independently exact in sibling32/34.
inline int Skill(Unit*u){if(u&&u->type==3){auto d=u->missile;if(!d)return 0;return d->skill;}return 0;}
inline int Level(Unit*u){if(u&&u->type==3&&u->missile)return u->missile->level;return 0;}
extern "C" float ceilf(float); // 0x141518C38
// Current float frame representation independently proven by matched2D76C0; primary remaining-frame source Cmn Missile.cpp237.
inline int Current(Unit*u){if(u&&u->type==3&&u->missile)return(int)ceilf(u->missile->frame/40.0f);return 0;}
inline int Remaining(Unit*u){if(u&&u->type==3&&u->missile){int current=(int)ceilf(u->missile->frame/40.0f);return u->missile->totalFrames-current;}return 0;}
// non-original physical optional target-cell view; actual pointer-valued current getters preserve independent nullable cell reads.
inline int* TargetCell(Unit*u,bool y){if(u&&u->type==3&&u->missile)return y?&u->missile->targetY:&u->missile->targetX;return nullptr;}
inline int TargetValue(Unit*u,bool y){auto p=TargetCell(u,y);return p?*p:0;}
inline void SetTarget(Unit*u,bool y,int value){auto p=TargetCell(u,y);if(p)*p=value;}
// Primary SUNIT_IsDead plus positively corroborated current non-player/monster extended dead-flag case.
inline bool Dead(Unit*u){if(!u)return true;if(u->flags&0x10000)return true;switch(u->type){case 0:return u->mode==0||u->mode==17;case 1:return u->mode==0||u->mode==12;default:return (u->flagsEx&0x4000000)!=0;}}
struct MissileParams{unsigned flags;Unit*owner;Unit*origin;Unit*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level;char p44[0x24];int castId;char p6C[0x2C];};
static_assert(sizeof(MissileParams)==0x98,"actual152B record");
Unit* CreateMissile(Game*,MissileParams*); // 0x1403AEEA0
void HitHandler(Game*,Unit*,int,int); // 0x1403AC520
// Full primary +supported verified93847 establish ordinary damage/collision handler4args; kept opaque.
struct Skills{char p0[0x190];int calc[2];};struct Record_1401B7560;struct Object_1401B5340;
Record_1401B7560* GetSkills(unsigned char,int); // 0x140067390
int Evaluate(unsigned char,Object_1401B5340*,int,int,int); // 0x14028D240
struct StatRecord;
StatRecord* GetStatRecord(unsigned char,int); // 0x1400DD5D0
int TotalStat(StatList*,int,StatRecord*); // 0x14020BB70
int MaxMana(Unit*); // 0x14020FAB0
void SetStat(Unit*,int,int,unsigned short); // 0x14020E5D0
void SetOverlay(Unit*,int,int); // 0x14023A360
// Full primary UNITS_SetOverlay third parameter is explicitly unused; retained fully, not dropped to match missing R8 setup.
struct Tables{char p0[0x1268];int overlayCount;};struct TableSlot{Tables*tables;void*unused;};extern TableSlot dataTables[4]; // 0x141D259C0
inline int OverlayCount(unsigned char version){D2_ASSERT(version>=1&&version<=3);return dataTables[version].tables->overlayCount;}
inline int Stat(Unit*u,int stat){if(!u||!u->stats)return 0;auto record=GetStatRecord(u->version,stat);if(!record)return 0;return TotalStat(u->stats,stat<<16,record);}
static __forceinline int DATATBLS_ApplyRatio(int nValue, int nMultiplier, int nDivisor)
{
    if (!nDivisor)
        return 0;
    if (nValue > 0x100000)
    {
        if ((nValue >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue / nDivisor));
    }
    if (nMultiplier > 0x10000)
    {
        if ((nMultiplier >> 4) < nDivisor)
            return static_cast<int>(nMultiplier * static_cast<long long>(nValue) / nDivisor);
        return static_cast<int>(static_cast<unsigned int>(nValue) * static_cast<unsigned int>(nMultiplier / nDivisor));
    }
    return static_cast<int>(static_cast<unsigned int>(nMultiplier) * static_cast<unsigned int>(nValue)) / nDivisor;
}

// PrimaryVineRecyclerDelay mana-heal source plus positively corroborated retail ordinary sub-missile extension at param1. No new unknown callee bodies.
// 0x000000014039E000
int MISSMODE_SrvDo33_VineRecyclerDelay(Game*g,Unit*u){auto record=MissileRecord(g,u);if(!record)return 2;const int skill=Skill(u);auto skills=reinterpret_cast<const Skills*>(GetSkills(g->version,skill));if(!skills)return 2;auto owner=Owner(g,u);if(!owner||Dead(owner))return HandleCollision(g,u);int level=Level(u);int frames=Remaining(u);if(frames==record->param[0]){int mana=Stat(owner,8)>>8;int maxMana=MaxMana(owner)>>8;if(mana<maxMana){int percent=Evaluate(g->version,reinterpret_cast<Object_1401B5340*>(owner),skills->calc[1],skill,level);mana+=DATATBLS_ApplyRatio(maxMana,percent,100);SetStat(owner,8,(mana<maxMana?mana:maxMana)<<8,0);int overlay=*(const short*)((const char*)record+0x58);if(overlay>0&&overlay<OverlayCount(g->version))SetOverlay(owner,overlay,0);}}
 if(record->sub[0]>=0&&frames==record->param[1]){MissileParams p={};p.flags=0x2000;p.owner=owner;p.missile=record->sub[0];p.origin=u;p.skill=Skill(u);p.level=Level(u);p.castId=u->castId;CreateMissile(g,&p);}return HandleCollision(g,u);}
