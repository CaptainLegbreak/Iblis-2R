#include "D2Assert.h"
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
struct SkillsTxt_140D0E260
{
    short nId;                              // 0x00
    char aUnknown02[0xA0 - 0x02];
    short nState;                           // 0xA0
};
struct Skill_140D0E260
{
    SkillsTxt_140D0E260* pTxt;              // 0x00
};
struct SkillList_140D0E260
{
    char aUnknown00[0x10];
    Skill_140D0E260* pLeft;                 // 0x10
};
struct Unit
{
    char aUnknown000[0x100];
    SkillList_140D0E260* pPath;             // 0x100
    char aUnknown108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD
};
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10

struct Entry_140D0E260
{
    char aUnknown00[0x20];
    unsigned char bFlag;                    // 0x20
    char aUnknown21[0x78 - 0x21];
};
struct Registry_1400D4F90
{
    char aUnknown0000[0x1610];
    Entry_140D0E260* pTable;                // 0x1610
};
Registry_1400D4F90* sub_00000001400D4F90();   // 0x00000001400D4F90

struct Record_1401B75D0
{
    char aUnknown00[0x10];
    unsigned char nFlags;                   // 0x10
    char aUnknown11[0x44 - 0x11];
};
Record_1401B75D0* sub_00000001401B75D0(unsigned char nVersion, int nIndex);   // 0x00000001401B75D0
void sub_00000001401CB130(void* pThis, Skill_140D0E260* pSkill, int nValue);   // 0x00000001401CB130
void sub_00000001401C9C40(void* pThis);   // 0x00000001401C9C40

inline bool IsFlagged_140D0E260(Skill_140D0E260* pSkill)
{
    Registry_1400D4F90* pRegistry = sub_00000001400D4F90();
    const int nSkill = pSkill->pTxt->nId;
    return nSkill != -1 && (unsigned int)(nSkill - 0x165) > 7 && nSkill != 0x172 && pRegistry->pTable[nSkill].bFlag;
}

// Clears the object's skill, then sets the player's left skill again when it is flagged and its state record has flag 2.
// 0x0000000140D0E260
void sub_0000000140D0E260(void* pThis)
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    Skill_140D0E260* pSkill = pPlayer->pPath->pLeft;
    sub_00000001401CB130(pThis, nullptr, 0);
    if (pSkill && IsFlagged_140D0E260(pSkill))
    {
        const int nState = pSkill->pTxt->nState;
        if (nState >= 0)
        {
            Record_1401B75D0* pRecord = sub_00000001401B75D0(pPlayer->tableIndex, nState);
            if (pRecord && pRecord->nFlags & 2)
                sub_00000001401CB130(pThis, pSkill, 0);
        }
    }
    sub_00000001401C9C40(pThis);
}
