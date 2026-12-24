#include "D2Assert.h"

// Moves an item onto another (command 0x29): first clears every hotkey bound to a charged skill the player has run out
// of, then sends the two unit ids, the target's body location and position, refreshes the source and plays the
// target's drop sound. Only for the pairs 0x14013C070 accepts.
struct D2DynamicPathStrc
{
    unsigned short wOffsetX;                // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wOffsetY;                // 0x04
    unsigned short wPosY;                   // 0x06
};
struct D2CoordStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};
struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    D2CoordStrc tGameCoords;                // 0x10
};
struct D2ItemDataStrc
{
    char _unk0x00[0x55];
    unsigned char nBodyLoc;                 // 0x55
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    unsigned int dwClassId;                 // 0x04
    int dwUnitId;                           // 0x08
    int dwAnimMode;                         // 0x0C
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x38 - 0x18];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x38
        D2StaticPathStrc* pStaticPath;      // 0x38
    };
};

struct SkillsTxt_14013C100
{
    short wSkillId;                         // 0x00
    char pad02[0x28 - 0x02];
    unsigned char nFlags;                   // 0x28
};
struct Skill_14013C100
{
    SkillsTxt_14013C100* pSkillsTxt;        // 0x00
    Skill_14013C100* pNextSkill;            // 0x08
    char pad10[0x30];
    int nQuantity;                          // 0x40
};
struct SkillList_14013C100
{
    Skill_14013C100* pFirstSkill;           // 0x00
};
struct Player_14013C100
{
    char pad000[0x100];
    SkillList_14013C100* pSkills;           // 0x100
};
Player_14013C100* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Object_140122F50
{
    char aData[0x1C];
};
extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0
extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
int sub_0000000140122F80();   // 0x0000000140122F80
void sub_0000000140124DE0(int nSlot);   // 0x0000000140124DE0

bool sub_000000014013C070(D2UnitStrc* pFirst, D2UnitStrc* pSecond);   // 0x000000014013C070
void sub_0000000140120D50(unsigned char nCommand, int nFirstId, int nSecondId, int nBodyLoc, int nX, int nY);   // 0x0000000140120D50
void sub_00000001400AE530(D2UnitStrc* pUnit);   // 0x00000001400AE530
int sub_00000001400AC000(D2UnitStrc* pUnit);   // 0x00000001400AC000
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

inline const Object_140122F50* GetHotkey_14013C100(int nSlot)
{
    return !g_0000000141DCF25F ? &g_0000000141D230B0[nSlot] : &g_0000000141D23270[sub_0000000140122F80() + nSlot];
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nX;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosX;
        return 0;
    }
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pStaticPath->tGameCoords.nY;
    default:
        if (pUnit->pDynamicPath)
            return pUnit->pDynamicPath->wPosY;
        return 0;
    }
}

inline unsigned char ITEMS_GetBodyLoc(D2UnitStrc* pItem)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->nBodyLoc;
    return 0xFF;
}

inline int UNITS_GetUnitId(D2UnitStrc* pUnit)
{
    int nUnitId = -1;
    if (pUnit)
        nUnitId = pUnit->dwUnitId;
    return nUnitId;
}

// 0x000000014013C100
void sub_000000014013C100(D2UnitStrc* pFirst, D2UnitStrc* pSecond)
{
    if (!sub_000000014013C070(pFirst, pSecond))
        return;

    Player_14013C100* pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2_ASSERT(pPlayer);

    if (pPlayer->pSkills)
    {
        for (Skill_14013C100* pSkill = pPlayer->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            SkillsTxt_14013C100* pSkillsTxt = pSkill->pSkillsTxt;
            if ((pSkillsTxt->nFlags & 0x10) && pSkill->nQuantity <= 0)
            {
                for (int i = 0; i < 16; ++i)
                {
                    if (*(const int*)GetHotkey_14013C100(i)->aData == pSkillsTxt->wSkillId)
                        sub_0000000140124DE0(i);
                }
            }
        }
    }

    const int nBodyLoc = ITEMS_GetBodyLoc(pSecond);
    sub_0000000140120D50(0x29, UNITS_GetUnitId(pFirst), pSecond->dwUnitId, nBodyLoc, UNITS_GetXPosition(pSecond), UNITS_GetYPosition(pSecond));
    sub_00000001400AE530(pFirst);
    sub_00000001400F0180(sub_00000001400AC000(pSecond), nullptr, nullptr, nullptr, false);
}
