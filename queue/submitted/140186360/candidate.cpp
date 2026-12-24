#include "D2Assert.h"

struct Object_1401B5340;
struct D2ActiveRoomStrc;
struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
    D2SkillStrc* pNextSkill;                // 0x08
    char pad10[0x34 - 0x10];
    int nCooldown;                          // 0x34
    char pad38[0x4C - 0x38];
    int nOwnerGUID;                         // 0x4C
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
};
struct D2UnitStrc
{
    char pad00[0x100];
    D2SkillListStrc* pSkills;               // 0x100
    char pad108[0x128 - 0x108];
    unsigned int secondaryFlags;            // 0x128
    char pad12C[0x1BD - 0x12C];
    unsigned char nVersion;                 // 0x1BD
};
struct Record_1401B7560
{
    char pad00[0x24];
    unsigned char nFlags24;                 // 0x24
    unsigned char nFlags25;                 // 0x25
    char pad26[0x180 - 0x26];
    int nRangeCalc;                         // 0x180
    char pad184[0x2EC - 0x184];
};
struct Settings_077F30
{
    char pad00[8];
    int nCounter;                           // 0x08
};
struct RoomCtx_140186360
{
    char pad00[0x1F8];
    int nMode;                              // 0x1F8
};
struct RoomData_140186360
{
    char pad00[0x90];
    RoomCtx_140186360* pCtx;                // 0x90
};
struct Room_140186360
{
    char pad00[0x18];
    RoomData_140186360* pData;              // 0x18
};

extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nOffset, int nId, int nLevel);   // 0x000000014028D240
int SKILLS_DoClientSkill(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel, int nArg3, bool bArg4);   // 0x0000000140182F20
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0

inline unsigned char Version(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

// 0x0000000140186360
int sub_0000000140186360(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    unsigned char nVersion = Version(pUnit);
    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkillId);
    if (!pRecord || !(pRecord->nFlags24 & 0x40))
        return 0;

    D2_ASSERT(pUnit);

    D2SkillListStrc* pList = pUnit->pSkills;
    if (!pList)
        return 0;
    D2SkillStrc* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return 0;
    for (; pSkill; pSkill = pSkill->pNextSkill)
    {
        if (pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1)
            break;
    }
    if (!pSkill)
        return 0;

    unsigned int nOld = (unsigned int)pSkill->nCooldown;
    unsigned int nCalc = (unsigned int)sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit), pRecord->nRangeCalc, nSkillId, nLevel);
    unsigned int nFactor = nCalc > 5 ? nCalc : 5;
    unsigned int nStep = nFactor * 40;
    unsigned int nNext = ((nOld - 1 + nStep) / nStep) * nStep + 1;
    if ((unsigned int)g_0000000141D22448->nCounter < nNext)
        return 1;

    if (!(pRecord->nFlags25 & 1))
    {
        Room_140186360* pRoom = reinterpret_cast<Room_140186360*>(UNITS_GetRoom(pUnit));
        if (!pRoom)
            goto Done;
        int nMode = pRoom->pData->pCtx->nMode;
        switch (nMode)
        {
        case 1:
        case 0x28:
        case 0x4B:
        case 0x67:
        case 0x6D:
            goto Done;
        }
    }
    pUnit->secondaryFlags |= 0x20000000;
    SKILLS_DoClientSkill(pUnit, nSkillId, nLevel, 0, true);
    pUnit->secondaryFlags &= 0xDFFFFFFF;
Done:
    pSkill->nCooldown = g_0000000141D22448->nCounter;
    return 1;
}
