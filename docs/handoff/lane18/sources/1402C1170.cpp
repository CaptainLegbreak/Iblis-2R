#include "D2Assert.h"
struct SkillRecord
{
    short nSkillId;                         // 0x00
};
struct Entry_140291B00
{
    SkillRecord* pRecord;                   // 0x00
    Entry_140291B00* pNext;                 // 0x08
    char pad10[0x28];
    int nLevel;                             // 0x38
    char pad3C[0x8];
    int nIndex;                             // 0x44
    char pad48[0x4];
    int n4C;                                // 0x4C
};
struct SkillList { Entry_140291B00* pFirst; };
struct Game_140291B00
{
    char pad00[0x100];
    SkillList* pSkills;                     // 0x100
    char pad108[0xB5];
    unsigned char nVersion;                 // 0x1BD
};
struct Context_1402C1170
{
    char pad00[0x28];
    Game_140291B00* pUnit;                  // 0x28
};
struct D2DataTablesStrc
{
    char pad0000[0x1500];
    int* pMaxLevel;                         // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline const int& Max(const int& a, const int& b) { return a < b ? b : a; }
inline const int& Min(const int& a, const int& b) { return b < a ? b : a; }
int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180
int sub_000000014028DCD0(unsigned char nVersion, Game_140291B00* pUnit, unsigned char nFlag, int nSkillId, int nLevel);   // 0x000000014028DCD0
// iblis: differs this caller passes the version in cl and the unit in rdx

// A skill formula's value at the level the unit has the skill at.
// 0x00000001402C1170
int sub_00000001402C1170(unsigned char nVersion, int nSkillId, int nFlag, void* pUnused, Context_1402C1170* pContext)
{
    if (!pContext)
        return 0;
    Game_140291B00* pUnit = pContext->pUnit;
    int nResult = 0;
    if (pUnit && pUnit->pSkills)
    {
        // the unit's own copy of the skill: the one that came from no item, else the one of the highest level
        Entry_140291B00* pBest = nullptr;
        for (Entry_140291B00* pSkill = pUnit->pSkills->pFirst; pSkill; pSkill = pSkill->pNext)
        {
            if (pSkill->pRecord->nSkillId != nSkillId || pSkill->n4C != 0)
                continue;
            if (!pBest)
                pBest = pSkill;
            else if (pSkill->nIndex == -1)
                pBest = pSkill;
            else if (pBest->nIndex != -1 && pSkill->nLevel > pBest->nLevel)
                pBest = pSkill;
        }
        if (pBest)
        {
            int nLevel = pBest->nLevel;
            if (pBest->nIndex == -1)
                nLevel += sub_0000000140292180(pUnit, pBest, 0);
            const int* pMax = DATATBLS_GetDataTables(pUnit->nVersion)->pMaxLevel;
            nResult = nLevel > 0 ? nLevel : 0;
            if (nResult >= *pMax)
                nResult = *pMax;
        }
    }
    return sub_000000014028DCD0(nVersion, pUnit, (unsigned char)nFlag, nSkillId, nResult);
}
