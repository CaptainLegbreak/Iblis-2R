// 0x00000001402B68C0  D2Client skills
// D2R-only client start function 61 (skills.txt cltstfunc), used by Bind Demon: queues an entry (the unit and
// param1 - 1, clamped to 0..the +0x170 calc) in the manager's list at +0x2E8 when the +0x1A0 calc is positive, then an
// entry with the skill and a random bit in the list at +0x288, and starts as 0x140230390 does.

struct D2UnitStrc;

struct D2SkillsTxt
{
    char _unk0x00[0x170];
    int n170;                                        // +0x170
    char _unk0x174[0x2C];
    int dwCalc1A0;                                    // +0x1A0
};

struct D2SeedStrc
{
    unsigned int nLowSeed;
    unsigned int nHighSeed;
};

struct D2BindDemonIndexEntry
{
    D2UnitStrc* pUnit;                               // +0x00
    int nIndex;                                      // +0x08
};

struct D2BindDemonSkillEntry
{
    D2UnitStrc* pUnit;                               // +0x00
    int nSkillId;                                    // +0x08
    int nVariant;                                    // +0x0C
    int n10;                                         // +0x10
    bool b14;                                        // +0x14
};

struct D2SkillsManager
{
    char _unk0x00[0x288];
    char tList288[0x60];                             // +0x288
    char tList2E8[0x1];                              // +0x2E8
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_00000001403B7490(D2UnitStrc* pUnit);   // 0x00000001403B7490
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, int nCalc, int nSkillId, int nSkillLevel);   // 0x00000001403B5160
D2SkillsManager* sub_0000000140362360();   // 0x0000000140362360
void sub_00000001402B4460(void* pList, const D2BindDemonIndexEntry* pEntry);   // 0x00000001402B4460
void sub_0000000140221420(void* pList, const D2BindDemonSkillEntry* pEntry);   // 0x0000000140221420
D2SeedStrc* sub_000000014034A1E0(D2UnitStrc*); // 0x000000014034A1E0
int sub_0000000140230390(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel);   // 0x0000000140230390

// d2match: context SEED_RollRandomNumber
__forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

// 0x00000001402B68C0
int sub_00000001402B68C0(D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    if (pSkillsTxtRecord && !sub_00000001403B7490(pUnit))
    {
        const int nParam = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxtRecord->dwCalc1A0, nSkillId, nSkillLevel);
        if (nParam > 0)
        {
            const int nMax = sub_00000001403B5160(nDataSet, pUnit, pSkillsTxtRecord->n170, nSkillId, nSkillLevel);
            int nIndex = nParam - 1;
            if (nIndex < 0)
            {
                nIndex = 0;
            }
            else if (nIndex > nMax)
            {
                nIndex = nMax;
            }

            D2BindDemonIndexEntry tEntry;
            tEntry.pUnit = pUnit;
            tEntry.nIndex = nIndex;
            sub_00000001402B4460(sub_0000000140362360()->tList2E8, &tEntry);
        }
    }

    {
        D2BindDemonSkillEntry tEntry;
        tEntry.n10 = -1;
        tEntry.pUnit = pUnit;
        tEntry.nSkillId = nSkillId;
        tEntry.nVariant = SEED_RollRandomNumber(sub_000000014034A1E0(pUnit)) & 1;
        tEntry.b14 = true;
        sub_0000000140221420(sub_0000000140362360()->tList288, &tEntry);
    }

    return sub_0000000140230390(pUnit, nSkillId, nSkillLevel);
}
