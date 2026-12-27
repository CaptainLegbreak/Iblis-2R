#include "D2Assert.h"
struct SkillsTxt_1400BF8F0
{
    unsigned short wSkillId;                // 0x00
    char pad02[0x34 - 0x02];
    char nRange;                            // 0x34
    char pad35[0x4E - 0x35];
    short nSrvDoFunc;                       // 0x4E
};
struct Skill_1400BF8F0
{
    SkillsTxt_1400BF8F0* pSkillsTxt;        // 0x00
};
struct SkillList_1400BF8F0
{
    void* pFirst;                           // 0x00
    Skill_1400BF8F0* pLeft;                 // 0x08
    Skill_1400BF8F0* pRight;                // 0x10
};
struct D2UnitStrc
{
    int type;                               // 0x000
    char pad004[0x100 - 0x004];
    SkillList_1400BF8F0* pSkills;           // 0x100
    char pad108[0x124 - 0x108];
    unsigned int flags;                     // 0x124
};
struct Level_1400BF8F0
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomData_1400BF8F0
{
    char pad00[0x90];
    Level_1400BF8F0* pLevel;                // 0x90
};
struct D2ActiveRoomStrc
{
    char pad00[0x18];
    RoomData_1400BF8F0* data;               // 0x18
};
struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50
    char aData[0x1C];                       // the byte at +8: bound to the left button
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Player_1400BF8F0
{
    char pad00[0x1C];
    int nBinding;                           // 0x1C
    char pad20[0x24 - 0x20];
    int nSkillId;                           // 0x24
    char pad28[0x4C - 0x28];
    int nState;                             // 0x4C
    char pad50[0xB8 - 0x50];
};
struct Entry_1400BF8F0
{
    char pad00[0x1A];
    bool bNeedsTarget;                      // 0x1A
    char pad1B[0x78 - 0x1B];
};
struct Owner_1400D5AD0
{
    char pad0000[0xD28];
    Player_1400BF8F0 aPlayers[8];           // 0x0D28
    char pad12E8[0x1610 - 0x12E8];
    Entry_1400BF8F0* pSkills;               // 0x1610
};
D2UnitStrc* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void* sub_00000001400D3210(void* pA, unsigned int nPlayer);   // 0x00000001400D3210
bool sub_00000001400D5AD0(Owner_1400D5AD0* pOwner, D2UnitStrc* pUnit, D2UnitStrc* pTarget);   // 0x00000001400D5AD0
int sub_000000014006D0B0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nValue);   // 0x000000014006D0B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
int sub_000000014028F730(D2UnitStrc* pUnit);   // 0x000000014028F730
int sub_0000000140255BE0(D2UnitStrc* pUnit, unsigned int nEntry);   // 0x0000000140255BE0
// iblis: differs the caller tests eax, not rax, after the call

inline Skill_1400BF8F0* UNITS_GetLeftSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pLeft;
}
inline Skill_1400BF8F0* UNITS_GetRightSkill(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->pSkills->pRight;
}
inline SkillsTxt_1400BF8F0* SKILLS_GetSkillsTxtRecordFromSkill(Skill_1400BF8F0* pSkill)
{
    return pSkill ? pSkill->pSkillsTxt : nullptr;
}
inline int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (pRoom->data->pLevel->nLevelId)
        {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return 1;
        }
    }
    return 0;
}
inline int SKILLS_GetRange(D2UnitStrc* pUnit, SkillsTxt_1400BF8F0* pSkill)
{
    int nRange = pSkill->nRange;
    if (nRange == 3)
    {
        nRange = sub_000000014028F730(pUnit) ? 2 : 1;
        if (pUnit->type == 0 && nRange != 1 && sub_0000000140255BE0(pUnit, 39))
            nRange = 1;
    }
    return nRange;
}
inline bool IsMovementSkill(int nSkill) { return nSkill == 357 || nSkill == 358 || nSkill == 370; }

// Tells whether the player's chosen skill still goes ahead with no target in reach.
// 0x00000001400BF8F0
void sub_00000001400BF8F0(Owner_1400D5AD0* pOwner, unsigned int nPlayer, bool* pResult)
{
    Player_1400BF8F0* pPlayer = &pOwner->aPlayers[nPlayer];
    D2UnitStrc* pUnit = sub_000000014006B290(nPlayer);
    if (g_0000000141DCF25F)
    {
        *pResult = !IsMovementSkill(pPlayer->nSkillId);
        D2UnitStrc* pTarget = (D2UnitStrc*)sub_00000001400D3210(pOwner, nPlayer);
        if (pTarget && pOwner->pSkills[pPlayer->nSkillId].bNeedsTarget && sub_00000001400D5AD0(pOwner, pUnit, pTarget))
        {
            *pResult = false;
            pPlayer->nState = 2;
        }
        return;
    }
    Skill_1400BF8F0* pSkill = *(const bool*)&g_0000000141D230B0[pPlayer->nBinding].aData[8] ? UNITS_GetLeftSkill(pUnit) : UNITS_GetRightSkill(pUnit);
    SkillsTxt_1400BF8F0* pRecord = SKILLS_GetSkillsTxtRecordFromSkill(pSkill);
    if (!pRecord)
    {
        *pResult = true;
        return;
    }
    if (pRecord->nSrvDoFunc == 19)
    {
        D2UnitStrc* pTarget = (D2UnitStrc*)sub_00000001400D3210(pOwner, nPlayer);
        if (!(pTarget && (pTarget->flags & 4) && sub_000000014006D0B0(pUnit, pTarget, -1) && !DUNGEON_IsRoomInTown(UNITS_GetRoom(pUnit))))
            *pResult = true;
        return;
    }
    if (SKILLS_GetRange(pUnit, pRecord) != 1)
        *pResult = true;
}
