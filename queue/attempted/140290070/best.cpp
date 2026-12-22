#include "D2Assert.h"
#include <string.h>
// Adds a skill granted by an owner to a player's skill list, or takes it away: on removal the left and right skills
// fall back to skill 0 when they were this one, the used skill is cleared, and the node goes back to the pool.
// A new node gets the record's mode when it is one of 7, 8, 10, 11 or 18, else 10.
typedef unsigned char uint8_t;
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);

struct Record_1401B7560
{
    char unk0x000[0x30];
    char nMode;                             // 0x30
    char unk0x031[0x2EC - 0x31];
};
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

struct Skill_140290070
{
    Record_1401B7560* pRecord;              // 0x00
    Skill_140290070* pNext;                 // 0x08
    int nMode;                              // 0x10
    int unk0x14;                            // 0x14
    char unk0x18[0x20];
    int nLevel;                             // 0x38
    int unk0x3C;                            // 0x3C
    char unk0x40[4];
    int nValue;                             // 0x44
    int nQuantity;                          // 0x48
    int nFlags;                             // 0x4C
};
struct Skills_140290070
{
    Skill_140290070* pFirst;                // 0x00
    Skill_140290070* pLeft;                 // 0x08
    Skill_140290070* pRight;                // 0x10
    Skill_140290070* pUsed;                 // 0x18
};
struct Unit_140290070
{
    int dwUnitType;                         // 0x000
    char unk0x004[0xFC];
    Skills_140290070* pHolder;              // 0x100
    char unk0x108[0xB5];
    uint8_t nVersion;                       // 0x1BD
};
struct Unit_140290290;
struct Unit_140290350;
void sub_0000000140290290(Unit_140290290* pUnit, int nId, int nValue);   // 0x0000000140290290
void sub_0000000140290350(Unit_140290350* pUnit, int nId, int nValue);   // 0x0000000140290350

struct Node_0000000140297050;
Node_0000000140297050* sub_0000000140297050();   // 0x0000000140297050
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E152C0;   // 0x0000000141E152C0
extern _RTL_SRWLOCK g_0000000141E15358;   // 0x0000000141E15358

inline void FreeSkill_140290070(Skill_140290070* pSkill)
{
    AcquireSRWLockExclusive(&g_0000000141E15358);
    sub_0000000140BC8180(&g_0000000141E152C0, (char*)pSkill);
    ReleaseSRWLockExclusive(&g_0000000141E15358);
}

// 0x0000000140290070
void sub_0000000140290070(Unit_140290070* pUnit, int nValue, int nSkillId, int nLevel, int nQuantity, int bRemove)
{
    if (!pUnit || pUnit->dwUnitType != 0 || nLevel <= 0)
        return;
    Record_1401B7560* pRecord = sub_000000014006CD90(pUnit->nVersion, nSkillId);
    if (!pRecord)
        return;
    Skills_140290070* pSkills = pUnit->pHolder;
    if (!pSkills)
        return;
    if (bRemove)
    {
        Skill_140290070* pRight = pSkills->pRight;
        Skill_140290070* pLeft = pSkills->pLeft;
        const int nRightId = *(short*)pRight->pRecord;
        if (nSkillId == *(short*)pLeft->pRecord && pLeft->nValue == nValue)
            sub_0000000140290290((Unit_140290290*)pUnit, 0, -1);
        if (nSkillId == nRightId && pRight->nValue == nValue)
            sub_0000000140290350((Unit_140290350*)pUnit, 0, -1);
        if (pSkills->pUsed && nSkillId == *(short*)pSkills->pUsed->pRecord)
            pSkills->pUsed = nullptr;
        Skill_140290070* pPrev = nullptr;
        for (Skill_140290070* pSkill = pSkills->pFirst; pSkill; pPrev = pSkill, pSkill = pSkill->pNext)
        {
            if (pSkill->nValue == nValue && pSkill->pRecord == pRecord)
            {
                if (pPrev)
                    pPrev->pNext = pSkill->pNext;
                else
                    pSkills->pFirst = pSkill->pNext;
                FreeSkill_140290070(pSkill);
                return;
            }
        }
        return;
    }
    Skill_140290070* pLast = nullptr;
    for (Skill_140290070* pSkill = pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
    {
        if (pSkill->nValue == nValue && pSkill->pRecord == pRecord)
        {
            pSkill->nQuantity = nQuantity;
            pSkill->nFlags = 1;
            pSkill->nLevel = nLevel;
            return;
        }
        pLast = pSkill;
    }
    Skill_140290070* pNew = (Skill_140290070*)sub_0000000140297050();
    memset(&pNew->pNext, 0, 0x48);
    pNew->pRecord = pRecord;
    int nMode = pRecord->nMode;
    switch (nMode)
    {
    case 7:
    case 8:
    case 10:
    case 11:
    case 18:
        break;
    default:
        nMode = 10;
        break;
    }
    pNew->nMode = nMode;
    pNew->nFlags = 1;
    pNew->nLevel = nLevel;
    pNew->nQuantity = nQuantity;
    pNew->nValue = nValue;
    if (pLast)
        pLast->pNext = pNew;
    else
        pSkills->pFirst = pNew;
}
