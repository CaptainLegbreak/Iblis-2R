#include "D2Assert.h"
struct SkillRecord_140193570 {short nId;};
struct Skill_140193570{SkillRecord_140193570* pRecord;Skill_140193570* pNext;unsigned int unk10;unsigned int nFlags;char unk18[0x40-0x18];int nRank;char unk3C[8];int nOwner;char unk48[4];int nDisabled;};
struct Skills_140193570{Skill_140193570* pFirst;};
struct Unit_140193570{char unk0[0x100];Skills_140193570* pSkills;};
// 0x0000000140193570
void sub_0000000140193570(Unit_140193570* pUnit,int nId)
{
 D2_ASSERT(pUnit);
 if(!pUnit->pSkills)return;
 Skill_140193570* p=pUnit->pSkills->pFirst;if(!p)return;
 Skill_140193570* pBest=nullptr;
 do{if(p->pRecord->nId==nId && !p->nDisabled){if(!pBest)pBest=p;else if(p->nOwner==-1)pBest=p;else if(pBest->nOwner!=-1 && p->nRank>pBest->nRank)pBest=p;}p=p->pNext;}while(p);
 if(pBest && (pBest->nFlags&1))pBest->nFlags|=2;
}
