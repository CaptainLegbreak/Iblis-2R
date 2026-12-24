#include "D2Assert.h"
extern int g_PlayerIndex;   // 0x0000000141DD2314
struct SkillsTxt_140C8A9A0
{
    short nId;                              // 0x00
    char aUnknown02[0xA0 - 0x02];
    short nState;                           // 0xA0
};
struct Skill_140C8A9A0
{
    SkillsTxt_140C8A9A0* pTxt;              // 0x00
};
struct SkillList_140C8A9A0
{
    char aUnknown00[0x10];
    Skill_140C8A9A0* pLeft;                 // 0x10
};
struct Unit
{
    char aUnknown000[0x100];
    SkillList_140C8A9A0* pPath;             // 0x100
    char aUnknown108[0x1BD - 0x108];
    unsigned char tableIndex;               // 0x1BD
};
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290

struct Entry_140C8A9A0
{
    char aUnknown00[0x20];
    unsigned char bFlag;                    // 0x20
    char aUnknown21[0x78 - 0x21];
};
struct Registry_1400BD800
{
    char aUnknown0000[0x1610];
    Entry_140C8A9A0* pTable;                // 0x1610
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800

struct Record_140180910
{
    char aUnknown00[0x10];
    unsigned char nFlags;                   // 0x10
    char aUnknown11[0x44 - 0x11];
};
Record_140180910* sub_0000000140180910(unsigned char nVersion, int nIndex);   // 0x0000000140180910
void sub_0000000140188BD0(void* pThis, Skill_140C8A9A0* pSkill, int nValue);   // 0x0000000140188BD0
void sub_0000000140187830(void* pThis);   // 0x0000000140187830

inline bool IsFlagged_140C8A9A0(Skill_140C8A9A0* pSkill)
{
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    const int nSkill = pSkill->pTxt->nId;
    return nSkill != -1 && (unsigned int)(nSkill - 0x165) > 7 && nSkill != 0x172 && pRegistry->pTable[nSkill].bFlag;
}

// Clears the object's skill, then sets the player's left skill again when it is flagged and its state record has flag 2.
// 0x0000000140C8A9A0
void sub_0000000140C8A9A0(void* pThis)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);
    Skill_140C8A9A0* pSkill = pPlayer->pPath->pLeft;
    sub_0000000140188BD0(pThis, nullptr, 0);
    if (pSkill && IsFlagged_140C8A9A0(pSkill))
    {
        const int nState = pSkill->pTxt->nState;
        if (nState >= 0)
        {
            Record_140180910* pRecord = sub_0000000140180910(pPlayer->tableIndex, nState);
            if (pRecord && pRecord->nFlags & 2)
                sub_0000000140188BD0(pThis, pSkill, 0);
        }
    }
    sub_0000000140187830(pThis);
}
