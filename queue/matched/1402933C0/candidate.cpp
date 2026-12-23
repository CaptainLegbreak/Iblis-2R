#include "D2Assert.h"

struct D2UnitStrc;
struct UnitEvent;
struct D2SkillListStrc;
struct D2StatListStrc;
struct D2GameStrc
{
    char p000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2DynamicPathStrc
{
    unsigned short nOffsetX;                // 0x000
    unsigned short nX;                      // 0x002
    unsigned short nOffsetY;                // 0x004
    unsigned short nY;                      // 0x006
    char p008[0x68];
    D2UnitStrc* pTargetUnit;                // 0x070
};
struct D2StaticPathStrc
{
    char p000[0x10];
    int nX;                                 // 0x010
    int nPosY;                              // 0x014
};
struct D2AiControlStrc
{
    char p000[0x60];
    D2GameStrc* pGame;                      // 0x060
    int dwOwnerGUIDEx;                      // 0x068
    int nOwnerType;                         // 0x06C
};
struct D2MonsterDataStrc
{
    char p000[0x38];
    D2AiControlStrc* pAiControl;            // 0x038
};
struct D2MissileDataStrc
{
    char p000[0x30];
    int nTargetX;                           // 0x030
    int nTargetY;                           // 0x034
};
struct D2ClientStrc;
struct D2PlayerDataStrc
{
    char p000[0xF0];
    D2ClientStrc* pClient;                  // 0x0F0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    union { D2MonsterDataStrc* pMonsterData; D2MissileDataStrc* pMissileData; D2PlayerDataStrc* pPlayerData; };// 0x010
    char p018[0x20];
    union { D2DynamicPathStrc* pDynamicPath; D2StaticPathStrc* pStaticPath; };// 0x038
    char p040[0x48];
    D2StatListStrc* stats;                  // 0x088
    char p090[0x48];
    void* pUnkD8;                           // 0x0D8
    char p0E0[0x20];
    D2SkillListStrc* pSkills;               // 0x100
    char p108[0x1C];
    unsigned int dwFlagEx;                  // 0x124
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
    int nNode;                              // 0x130
    char p134[0x14];
    UnitEvent* pEvents;                     // 0x148
    char p150[0x6D];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2SkillsTxt
{
};
struct StatRecord;
struct StatList;

StatRecord* sub_00000001400F94C0(unsigned char nVersion, int nStat);   // 0x00000001400F94C0
int sub_0000000140250F10(D2StatListStrc* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
// iblis: differs the same objects under the type names this unit uses

inline int GetStat(D2UnitStrc* pUnit, int nStat, unsigned short nLayer)
{
    if (!pUnit)
        return 0;
    D2StatListStrc* pStats = pUnit->stats;
    if (!pStats)
        return 0;
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, (nStat << 16) + nLayer, pRecord);
}

// SKILLS_CalculateMasteryBonus (1.14d 0x00644C90, body from Iblis-Codex): the unit's mastery stat for an element's damage type.
// 0x00000001402933C0
int sub_00000001402933C0(D2UnitStrc* pUnit, int nElementType)
{
    switch (nElementType)
    {
    case 1:
        return GetStat(pUnit, 329, 0);
    case 2:
        return GetStat(pUnit, 330, 0);
    case 3:
        return GetStat(pUnit, 357, 0);
    case 4:
    case 12:
        return GetStat(pUnit, 331, 0);
    case 5:
        return GetStat(pUnit, 332, 0);
    default:
        return 0;
    }
}
