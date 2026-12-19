// Actual complete Codex ItemsMagic.cpp296 AssignLegacyStaffMods, proved by exact3CAC70 caller.
#include "D2Assert.h"
struct D2SeedStrc {unsigned low,high;};struct ItemData {int quality;D2SeedStrc seed;};
struct D2StatListStrc {char gap[0x1c];int flags;int state;char gap24[0x44];D2StatListStrc*previous;char gap70[0x60];D2StatListStrc*last;D2StatListStrc*myStats;};
struct D2UnitStrc {int type,classId;unsigned id;char gapc[4];ItemData*data;char gap18[0x70];D2StatListStrc*stats;char gap90[0x12d];unsigned char version;};
// Full unchanged matched26E040 getter visible privately to expose real clobbers; no helper rework.
static __declspec(noinline) int* sub_000000014026E040(D2UnitStrc*);
// 0x14026E040
static int* sub_000000014026E040(D2UnitStrc*u){if(u&&u->type==4&&u->data)return reinterpret_cast<int*>(&u->data->seed);return nullptr;}
inline D2SeedStrc* ITEMS_GetItemSeed(D2UnitStrc*u){return reinterpret_cast<D2SeedStrc*>(sub_000000014026E040(u));}
// Non-original explicit first-callsite inline expansion of the real nullable seed getter, modelling observed LTCG.
inline D2SeedStrc* FirstSeed(D2UnitStrc*u){if(u&&u->type==4){if(auto d=u->data)return &d->seed;}return nullptr;}
inline unsigned RollSeed(D2SeedStrc*s){unsigned long long n=0x6ac690c5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
D2StatListStrc* sub_0000000140253420(int,int,int,unsigned); // 0x140253420
void sub_0000000140253E30(D2UnitStrc*,D2StatListStrc*,int); // 0x140253E30
int STATLIST_SetStatValue(unsigned char,D2StatListStrc*,int,int,unsigned short); // 0x140254220
inline unsigned GAME_GetUnitGUID(D2UnitStrc*u){D2_ASSERT(u);return u->id;}
// Complete real StatsEx.cpp state/flag lookup; current retail non-null unit contract matches exact254C70.
inline D2StatListStrc* STATLIST_GetStatListFromUnitStateAndFlag(D2UnitStrc*u,int state,int flags){D2_ASSERT(u);auto ex=u->stats;if(ex&&(ex->flags&0x80000000u)){auto list=ex->last;if(flags&0x2000){list=ex->myStats;flags&=~0x2000;}while(list){if(list->state==state&&(!flags||(flags&list->flags)))return list;list=list->previous;}}return nullptr;}
inline void STATLIST_SetStatIfListIsValid(D2StatListStrc*s,int stat,int value,unsigned short layer,D2UnitStrc*unit){if(s)STATLIST_SetStatValue(unit?unit->version:0,s,stat,value,layer);}
// 0x1403CA010
void sub_00000001403CA010(D2UnitStrc* pItem, int nItemLevel, int nClassFirstSkillId)
{
    int nSkills[3] = { -1, -1, -1 };
    int nRoll = RollSeed(FirstSeed(pItem)) % 100;
    int nSkillCount;
    if (nRoll > 90)
        nSkillCount = 3;
    else if (nRoll > 70)
        nSkillCount = 2;
    else if (nRoll > 30)
        nSkillCount = 1;
    else
        return;
    int nBaseTier = 1;
    if (nItemLevel > 24)
        nBaseTier = 4;
    else if (nItemLevel > 18)
        nBaseTier = 3;
    else if (nItemLevel > 11)
        nBaseTier = 2;
    for (int i = 0; i < nSkillCount; ++i)
    {
        nRoll = RollSeed(ITEMS_GetItemSeed(pItem)) % 100;
        // Non-original exhaustive partition of the same real four tier-roll intervals.
        int nTier;
        if(nRoll>80)nTier=nBaseTier+1;
        else if(nRoll>30)nTier=nBaseTier;
        else if(nRoll>10)nTier=nBaseTier-1;
        else nTier=nBaseTier-2;
        nItemLevel = nTier;
        if (nItemLevel < 1)
            nItemLevel = 1;
        // Non-original semantic snapshot of the selected tier offset, invariant across rerolls.
        const int tierOffset = 5 * (nItemLevel - 1);
        int nSkillId;
        do
        {
            const int nSkillRoll = RollSeed(ITEMS_GetItemSeed(pItem)) % 5;
            nSkillId = nClassFirstSkillId + tierOffset + nSkillRoll;
        }
        while (nSkillId == 73 || nSkillId == nSkills[0] || nSkillId == nSkills[1] || nSkillId == nSkills[2]);
        nSkills[i] = nSkillId;
        nItemLevel = 1;
        nRoll = RollSeed(ITEMS_GetItemSeed(pItem)) % 100;
        if (nRoll >= 90)
            nItemLevel = 3;
        else if (nRoll >= 60)
            nItemLevel = 2;
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitStateAndFlag(pItem, 0, 0x40);
        if (!pStatList)
        {
            pStatList = sub_0000000140253420(0x40,0,4,GAME_GetUnitGUID(pItem));
            sub_0000000140253E30(pItem, pStatList, 1);
        }
        if (pStatList)
            STATLIST_SetStatIfListIsValid(pStatList, 107, nItemLevel, nSkillId,pItem);
    }
}