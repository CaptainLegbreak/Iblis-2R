struct Unit_1400E0770;
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit_1400E0770* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the parameters the caller really passes, and types of this unit

struct SkillsTxt_1400E0770
{
    char unk0x00[0x4E];
    short nMode;                            // 0x4E
};

struct Skill_1400E0770
{
    SkillsTxt_1400E0770* pRecord;           // 0x00
    char unk0x08[0x2C];
    unsigned char bStop;                    // 0x34
};

struct SkillList_1400E0770
{
    char unk0x00[0x18];
    Skill_1400E0770* pUsedSkill;            // 0x18
};

struct Unit_1400E0770
{
    int dwUnitType;                         // 0x00
    char unk0x04[0x04];
    int dwUnitId;                           // 0x08
    char unk0x0C[0xF4];
    SkillList_1400E0770* pSkills;           // 0x100
    char unk0x108[0xB5];
    unsigned char nDataSet;                 // 0x1BD
};

#pragma pack(push, 1)
struct StopSkillPacket_1400E0770
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned short nSkillId;                // 0x06
    unsigned int nTick;                     // 0x08
};
#pragma pack(pop)

SkillsTxt_1400E0770* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// iblis: differs the parameters the caller really passes, and types of this unit
bool sub_000000014023D4E0(Unit_1400E0770* pUnit);   // 0x000000014023D4E0
// iblis: differs the parameters the caller really passes, and types of this unit
void* SKILLS_SwapDualWieldSkill(Unit_1400E0770* pUnit, int nArg2);   // 0x0000000140183D60
extern int g_0000000141C79000[8];   // 0x0000000141C79000
// iblis: differs the parameters the caller really passes, and types of this unit
extern unsigned int g_0000000141DD2360;   // 0x0000000141DD2360
extern unsigned int g_0000000141DCF2F0[8];   // 0x0000000141DCF2F0
void sub_00000001400CF410(int nEvent, Unit_1400E0770* pUnit, void* pArg);   // 0x00000001400CF410
// iblis: differs the parameters the caller really passes, and types of this unit
void MONSTER_HandleMonsterCommand(int nEvent, Unit_1400E0770* pUnit, void* pArg, int nValue);   // 0x00000001400BA4F0
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_00000001400D8320(int nEvent, Unit_1400E0770* pUnit, void* pArg, int nValue);   // 0x00000001400D8320
// iblis: differs the parameters the caller really passes, and types of this unit
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit_1400E0770* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
// iblis: differs the parameters the caller really passes, and types of this unit
int sub_0000000140190620(Unit_1400E0770* pUnit, int nSkillId, int nArg3);   // 0x0000000140190620
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_0000000140193570(Unit_1400E0770* pUnit, int nSkillId);   // 0x0000000140193570
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_00000001402554A0(Unit_1400E0770* pUnit, int nState, int nOn);   // 0x00000001402554A0
// iblis: differs the parameters the caller really passes, and types of this unit

inline Unit_1400E0770* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

inline Skill_1400E0770* UNITS_GetUsedSkill(Unit_1400E0770* pUnit)
{
    if (!pUnit->pSkills)
        return nullptr;
    return pUnit->pSkills->pUsedSkill;
}

inline int* FindPlace(int nUnitId)
{
    int* p = g_0000000141C79000;
    for (; p != g_0000000141C79000 + 8; ++p)
    {
        if (*p == nUnitId)
            break;
    }
    return p;
}

inline bool PLAYERS_GetLastTick(Unit_1400E0770* pUnit, unsigned int* pTick)
{
    int* p = FindPlace(pUnit->dwUnitId);
    if (p == g_0000000141C79000 + 8)
        return false;
    *pTick = g_0000000141DCF2F0[p - g_0000000141C79000];
    return true;
}

inline void UNITS_SendEvent(int nEvent, Unit_1400E0770* pUnit)
{
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_00000001400D8320(nEvent, pUnit, nullptr, 0);
        break;
    case 1:
        MONSTER_HandleMonsterCommand(nEvent, pUnit, nullptr, 0);
        break;
    case 2:
        sub_00000001400CF410(nEvent, pUnit, nullptr);
        break;
    }
}

inline void SKILLS_StopUsedSkill(Unit_1400E0770* pUnit)
{
    if (Skill_1400E0770* pSkill = UNITS_GetUsedSkill(pUnit))
        pSkill->bStop = 1;
}

// The server says that a unit's skill has to stop: ends it by its kind, or puts the unit back to standing.
// 0x00000001400E0770
void sub_00000001400E0770(const StopSkillPacket_1400E0770* pPacket)
{
    int nUnitId = pPacket->nUnitId;
    unsigned short nSkillId = pPacket->nSkillId;
    unsigned int nTick = pPacket->nTick;
    Unit_1400E0770* pUnit = CLIENT_FindUnit(nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;
    SkillsTxt_1400E0770* pRecord = sub_0000000140067390(pUnit->nDataSet, nSkillId);
    if (!pRecord)
        return;
    Skill_1400E0770* pSkill = UNITS_GetUsedSkill(pUnit);
    if ((!nSkillId || nSkillId == 5) && sub_000000014023D4E0(pUnit))
        SKILLS_SwapDualWieldSkill(pUnit, 0);
    if (!pSkill || pRecord != pSkill->pRecord)
        return;
    bool bLate = false;
    unsigned int nLastTick;
    if (PLAYERS_GetLastTick(pUnit, &nLastTick))
    {
        unsigned int n = nTick > 0 ? nTick : g_0000000141DD2360;
        bLate = n >= nLastTick;
    }
    if ((pRecord->nMode == 67 || pRecord->nMode == 77 || pRecord->nMode == 78 || pRecord->nMode == 76) && (sub_000000014006B290(g_PlayerIndex) != pUnit || bLate))
    {
        switch (pRecord->nMode)
        {
        case 67:
            sub_0000000140193570(pUnit, nSkillId);
            break;
        case 77:
        case 78:
            SKILLS_StopUsedSkill(pUnit);
            break;
        case 76:
            sub_0000000140190620(pUnit, nSkillId, 0);
            break;
        }
        sub_00000001402554A0(pUnit, 18, 0);
        return;
    }
    if (bLate)
    {
        UNITS_SendEvent(7, pUnit);
        sub_00000001402554A0(pUnit, 12, 0);
    }
}
