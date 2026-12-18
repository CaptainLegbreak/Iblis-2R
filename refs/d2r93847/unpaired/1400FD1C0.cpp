// Based on Iblis-Codex's PLAYER_HandleStatChanged (1.14d 0x004609F0, Source/D2Client/UNIT/Player.cpp): the client's
// stat-change callback for player units (light radius/colour, granted skills, charged skills). D2R also handles
// stats 203/209 (a unit flag), reads the skill row before the branch, counts the class-only skill stat 107 when a
// granted skill is removed, and passes the data set to the getters.
struct D2GameStrc;
struct D2SkillStrc;
struct D2GfxLightStrc;
struct D2UnitStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x2C];
    char nValue0x2C;                                 // +0x2C
};

struct D2DataTables
{
    char _unk0x0000[0x14D0];
    int nStuff;                                      // +0x14D0
    int nShiftedStuff;                               // +0x14D4
};

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
void sub_00000001400E2A40(D2GfxLightStrc* pLight, unsigned char nRed, unsigned char nGreen, unsigned char nBlue);   // 0x00000001400E2A40
// iblis: differs the object is the unit's light (UNITS_GetLight 0x14034A580 returns D2GfxLightStrc*)
void sub_0000000140102060(D2UnitStrc* pUnit, int nRadius);   // 0x0000000140102060
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2UnitStrc* sub_00000001402F8120(D2UnitStrc* pItem, int nArg);   // 0x00000001402F8120
D2DataTables* DATATBLS_GetDataTables(unsigned char nDataSet); // 0x0000000140300A90
void sub_000000014033A000(D2UnitStrc* pUnit, int nOwnerGUID, int nSkillId, int nSkillLevel, int nCharges, int bRemove);   // 0x000000014033A000
// iblis: differs SKILLS_RefreshChargedSkill (Iblis-Codex): the callers pass six arguments (charges and a remove flag); the definition names four
int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned char nValue, int nUnused);   // 0x000000014033D1E0
D2SkillStrc* SKILLS_GetSkillById(D2UnitStrc* pUnit, int nSkillId, unsigned long long nOwnerGUID);   // 0x000000014033DCD0
// iblis: differs the owner GUID -1 is materialised as 'mov r8d, 0xFFFFFFFF' even with a zero register at hand: a 64-bit or value-object argument (see 0x140474D60), not an int
void sub_000000014033EA00_Forward(D2UnitStrc* pUnit, int nSkillId, void* szFile, int nLine);   // 0x000000014033EA00
void sub_000000014033EFB0(D2UnitStrc* pUnit, int nSkillId, int nArg1, int nArg2, const char* szFile, int nLine);   // 0x000000014033EFB0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2GfxLightStrc* UNITS_GetLight(const D2UnitStrc* pUnit);   // 0x000000014034A580
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void UNITS_SetFlag(D2UnitStrc* pItem, int nFlag, int bSet);   // 0x000000014034E140
int sub_000000014034FB00_TestFlag(D2UnitStrc* pUnit, int nFlag);   // 0x000000014034FB00

// 0x00000001400FD1C0
void PLAYER_HandleStatChanged(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pOther, int nLayer_StatId, int nPreviousValue, int nNewValue)
{
    if (!pOwner)
    {
        return;
    }

    const int nStatId = (unsigned int)nLayer_StatId >> 16;
    const unsigned char nDataSet = UNITS_GetDataSet(pOwner);
    switch (nStatId)
    {
    case 89:
        sub_0000000140102060(pOwner, nNewValue);
        break;

    case 90:
        if (UNITS_GetUnitType(pOwner) == 0 || UNITS_GetUnitType(pOwner) == 1)
        {
            D2GfxLightStrc* pLight = UNITS_GetLight(pOwner);
            if (pLight)
            {
                unsigned char nRed = 0xFF;
                unsigned char nGreen = 0xFF;
                unsigned char nBlue = 0xFF;
                if (nNewValue)
                {
                    nRed = nNewValue >> 16;
                    nGreen = nNewValue >> 8;
                    nBlue = nNewValue;
                }
                sub_00000001400E2A40(pLight, nRed, nGreen, nBlue);
            }
        }
        break;

    case 97:
    case 107:
        if (UNITS_GetUnitType(pOwner) == 0)
        {
            const int nSkillId = (unsigned short)nLayer_StatId;
            D2SkillStrc* pSkill = SKILLS_GetSkillById(pOwner, nSkillId, 0xFFFFFFFF);
            const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
            if (!nNewValue)
            {
                if (pSkill && sub_000000014033D1E0_GetSkillLevel(pOwner, pSkill, 0, 0) <= 0)
                {
#line 233 "D2Client\\src\\Unit\\Player.cpp"
                    const int nClassSkills = pSkillsTxtRecord->nValue0x2C == UNITS_GetUnitClassId(pOwner, __FILE__, __LINE__) ? STATLIST_UnitGetStatValue(pOwner, 107, nSkillId) : 0;
                    if (STATLIST_UnitGetStatValue(pOwner, 97, nSkillId) + nClassSkills <= 0)
                    {
#line 240 "D2Client\\src\\Unit\\Player.cpp"
                        sub_000000014033EA00_Forward(pOwner, nSkillId, (void*)__FILE__, __LINE__);
                    }
                }
            }
            else if (!pSkill)
            {
#line 246 "D2Client\\src\\Unit\\Player.cpp"
                if (nStatId == 97 || (pSkillsTxtRecord && pSkillsTxtRecord->nValue0x2C == UNITS_GetUnitClassId(pOwner, __FILE__, __LINE__)))
                {
#line 248 "D2Client\\src\\Unit\\Player.cpp"
                    sub_000000014033EFB0(pOwner, nSkillId, 0, 0, __FILE__, __LINE__);
                }
            }
        }
        break;

    case 204:
        if (UNITS_GetUnitType(pOwner) == 0)
        {
            const D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataSet);
            const int nLayer = (unsigned short)nLayer_StatId;
            const int nSkillId = nLayer >> pDataTables->nStuff;
            const int nSkillLevel = nLayer & pDataTables->nShiftedStuff;
            if (pOther)
            {
#line 264 "D2Client\\src\\Unit\\Player.cpp"
                const int nOwnerGUID = UNITS_GetUnitId(pOther, __FILE__, __LINE__);
                const int nCharges = STATLIST_UnitGetStatValue(pOther, nStatId, nLayer) & 0xFF;
                if (nCharges > 0 && sub_00000001402F8120(pOther, 0) == pOwner)
                {
                    sub_000000014033A000(pOwner, nOwnerGUID, nSkillId, nSkillLevel, nCharges, 0);
                }
                else
                {
                    sub_000000014033A000(pOwner, nOwnerGUID, nSkillId, nSkillLevel, 0, 1);
                }
            }
        }
        break;

    case 203:
    case 209:
        if (!sub_000000014034FB00_TestFlag(pOwner, 0x80000000))
        {
            UNITS_SetFlag(pOwner, 0x200000, 1);
        }
        break;
    }
}
