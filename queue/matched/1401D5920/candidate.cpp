#include "D2Assert.h"
struct SkillRecord_1401D5920 {short nId;};
struct Skill_1401D5920{SkillRecord_1401D5920* pRecord;Skill_1401D5920* pNext;unsigned int unk10;unsigned int nFlags;char unk18[0x38-0x18];int nRank;char unk3C[8];int nOwner;char unk48[4];int nDisabled;};
struct Skills_1401D5920{Skill_1401D5920* pFirst;};
struct Unit_1401D5920{char unk0[0x100];Skills_1401D5920* pSkills;};
// 0x00000001401D5920
void sub_00000001401D5920(Unit_1401D5920* pUnit,int nId)
{
 D2_ASSERT(pUnit);
 if(!pUnit->pSkills)return;
 Skill_1401D5920* p=pUnit->pSkills->pFirst;if(!p)return;
 Skill_1401D5920* pBest=nullptr;
 do{if(p->pRecord->nId==nId && !p->nDisabled){if(!pBest)pBest=p;else if(p->nOwner==-1)pBest=p;else if(pBest->nOwner!=-1 && p->nRank>pBest->nRank)pBest=p;}p=p->pNext;}while(p);
 if(pBest && (pBest->nFlags&1))pBest->nFlags|=2;
}


