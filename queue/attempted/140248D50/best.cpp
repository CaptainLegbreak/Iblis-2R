#include "D2Assert.h"
#include <string.h>
struct Record_1401B7560
{
    char unk0x000[0x30];
    signed char nAnim;                      // 0x030
    signed char nMonsterAnim;               // 0x031
    char unk0x032[0x82];
    short nPassiveState;                    // 0x0B4
    char unk0x0B6[0xCE];
    short nMaxLevel;                        // 0x184
    char unk0x186[0x166];
};
struct Skill
{
    Record_1401B7560* pSkillsTxt;           // 0x00
    Skill* pNext;                           // 0x08
    int nMode;                              // 0x10
    int unk0x14[11];                        // 0x14
    int nLevel;                             // 0x40
    int unk0x44[2];                         // 0x44
    int nOwnerGUID;                         // 0x4C
    int unk0x50[2];                         // 0x50
};
struct SkillList
{
    Skill* pFirstSkill;                     // 0x00
};
struct Unit
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0xF8];
    SkillList* pSkills;                     // 0x100
    char unk0x108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0x0000[0x11B0];
    Record_1401B7560* pSkillsTxt;           // 0x11B0
    unsigned long long nSkillsTxtRecordCount;   // 0x11B8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
struct sub_0000000140B4D810_Object;
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
extern sub_0000000140B4D810_Object g_0000000141D26040;   // 0x0000000141D26040
extern _RTL_SRWLOCK g_0000000141D260D8;   // 0x0000000141D260D8
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nOn);   // 0x00000001402554A0
void SKILLS_RefreshSkill(Unit*, int, int);   // 0x0000000140248460
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

inline int SKILLS_GetPassiveState(unsigned char nVersion, int nSkillId)
{
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(nVersion, nSkillId);
    if (!pSkillsTxt || pSkillsTxt->nPassiveState <= 0)
        return 0;
    return pSkillsTxt->nPassiveState;
}

inline int SKILLS_GetMaxLevel(unsigned char nVersion, int nSkillId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nSkillId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nSkillId < pDataTables->nSkillsTxtRecordCount)
        {
            const short nMaxLevel = pDataTables->pSkillsTxt[nSkillId].nMaxLevel;
            return nMaxLevel <= 0 ? 20 : nMaxLevel;
        }
    }
    return 20;
}

inline int SKILLS_GetLevel(Skill* pSkill)
{
    return pSkill ? pSkill->nLevel : 0;
}

inline Skill* SKILLS_AllocSkill(Record_1401B7560* pSkillsTxt)
{
    AcquireSRWLockExclusive(&g_0000000141D260D8);
    Skill* pSkill = static_cast<Skill*>(sub_0000000140B4DC60(&g_0000000141D26040));
    ReleaseSRWLockExclusive(&g_0000000141D260D8);
    memset(pSkill, 0, sizeof(*pSkill));
    pSkill->pSkillsTxt = pSkillsTxt;
    return pSkill;
}

// Gives the unit a skill of its own, or one more level of it.
// 0x0000000140248D50
Skill* sub_0000000140248D50(Unit* pUnit, int nSkillId)
{
    if (!pUnit)
        return nullptr;
    Record_1401B7560* pSkillsTxt = sub_0000000140067390(pUnit->nVersion, nSkillId);
    if (!pSkillsTxt)
        return nullptr;
    const int nPassiveState = SKILLS_GetPassiveState(pUnit->nVersion, nSkillId);
    if (nPassiveState)
        sub_00000001402554A0(reinterpret_cast<D2UnitStrc*>(pUnit), nPassiveState, 1);
    SkillList* pList = pUnit->pSkills;
    if (!pList)
        return nullptr;
    Skill* pSkill = pList->pFirstSkill;
    while (pSkill && (pSkill->pSkillsTxt != pSkillsTxt || pSkill->nOwnerGUID != -1))
        pSkill = pSkill->pNext;
    if (pSkill)
    {
        int nLevel = pSkill->nLevel;
        if (nLevel < SKILLS_GetMaxLevel(pUnit->nVersion, nSkillId) || pUnit->dwUnitType == 1)
        {
            ++nLevel;
            pSkill->nLevel = nLevel;
        }
    }
    else
    {
        pSkill = SKILLS_AllocSkill(pSkillsTxt);
        if (pUnit->dwUnitType == 1)
            pSkill->nMode = pSkillsTxt->nMonsterAnim;
        else if (pUnit->dwUnitType == 0 && pUnit->dwClassId == 6 && nSkillId == 5)
            pSkill->nMode = 16;
        else
            pSkill->nMode = pSkillsTxt->nAnim;
        pSkill->nLevel = 1;
        pSkill->nOwnerGUID = -1;
        pSkill->pNext = nullptr;
        Skill* pLast = pList->pFirstSkill;
        if (pLast)
        {
            while (pLast->pNext)
                pLast = pLast->pNext;
            pLast->pNext = pSkill;
        }
        else
            pList->pFirstSkill = pSkill;
    }
    SKILLS_RefreshSkill(pUnit, nSkillId, 0);
    return pSkill;
}
