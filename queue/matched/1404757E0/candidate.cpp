// argument 4 of sub_00000001403B6880 (counting this, where there is one): never read, so the link dropped it, and what the original passed isn't known; the 0 stands for it
#include "D2Assert.h"

struct Record_1401B7560
{
    char p000[0x190];
    int dwCalc[4];                          // 0x190
};
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2SkillListStrc
{
    char p00[0x18];
    void* pUsedSkill;                       // 0x18
};
struct D2UnitStrc
{
    char p000[0x54];
    int dwSeqSpeed;                        // 0x054
    char p058[0xA8];
    D2SkillListStrc* pHolder;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90
int sub_00000001403B6880(D2UnitStrc* pUnit, int nArg2, int nArg3, void* pArg4, int* pArg5, int* pArg6, int* pArg7);   // 0x00000001403B6880
// iblis: differs D2UnitStrc is the unit that the definition calls Unit
int sub_00000001402C1610(unsigned char nVersion, D2UnitStrc* pUnit, int nCalc, int nSkill, int nLevel);   // 0x00000001402C1610
void* sub_0000000140430680(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMonster, int nMode, int nRings, short nFlags);   // 0x0000000140430680
void Kill(void* pGame, void* pUnit, D2UnitStrc* pKiller, int nFlag);   // 0x0000000140399A60
// iblis: differs the third argument is a unit here, its bits are not cut to an int

inline void* GetUsedSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pHolder ? pUnit->pHolder->pUsedSkill : nullptr;
}

inline void SetNoTreasure(D2UnitStrc* pUnit)
{
    pUnit->dwFlagEx |= 0x4000000;
}

// A monster egg hatches: up to the skill's first calculation of new monsters around it, then the egg dies.
// 0x00000001404757E0
int sub_00000001404757E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    Record_1401B7560* pSkillsTxt = sub_000000014006CD90(pGame->nItemsTxtVersion, nSkill);
    if (!pSkillsTxt)
        return 0;
    int nMode;
    // the fourth argument is never read, and the link removed it
    const int nMonster = sub_00000001403B6880(pUnit, 1, nSkill, nullptr, &nMode, nullptr, nullptr);
    if (nMonster < 0)
        return 0;
    if (!GetUsedSkill(pUnit))
        return 0;
    pUnit->dwSeqSpeed = 0;
    const int nCount = sub_00000001402C1610(pGame->nItemsTxtVersion, pUnit, pSkillsTxt->dwCalc[0], nSkill, nLevel);
    if (nCount > 0)
    {
        int nHatched = 0;
        D2UnitStrc* pMonster = static_cast<D2UnitStrc*>(sub_0000000140430680(pGame, pUnit, static_cast<short>(nMonster), nMode, -1, 0));
        if (pMonster)
        {
            SetNoTreasure(pMonster);
            nHatched = 1;
        }
        int nRings = 1;
        for (int i = 0; nHatched < nCount && nRings < 5 && i < nCount * 2; i++)
        {
            
            pMonster = static_cast<D2UnitStrc*>(sub_0000000140430680(pGame, pUnit, static_cast<short>(nMonster), 8, nRings, 0));
            if (pMonster)
            {
                SetNoTreasure(pMonster);
                nHatched++;
            }
            else
            {
                nRings++;
            }
        }
    }
    Kill(pGame, pUnit, pUnit, 1);
    return 1;
}
