// 0x00000001405D5AE0  D2Game\src\Ai\AiPet.cpp
// D2R-only (pet AI). The kinds of skill a pet's skill list holds, as flags: by each entry's kind (+0x24); a skill
// with the record flag at 0x141D996D0 adds 8 unless the entry says otherwise (+0x25). The entries are the 0x28-byte
// ones 0x1405D2710 builds.

struct D2UnitStrc;

struct D2SkillsTxt
{
    unsigned char pad0000[0x27];
    unsigned char nFlags27;                            // +0x27
};

struct AiPetSkillEntry
{
    unsigned char pad0000[0x14];
    int nSkillId;                                      // +0x14
    unsigned char pad0018[0x24 - 0x18];
    unsigned char nKind;                               // +0x24
    unsigned char bNoRecordFlag;                       // +0x25
    unsigned char pad0026[0x28 - 0x26];
};

struct AiPetSkillEntries
{
    AiPetSkillEntry* pEntries;                         // +0x00
    unsigned long long nEntries;                       // +0x08
};

struct AiPetState
{
    unsigned char pad0000[0x14];
    unsigned char nFlags14;                            // +0x14
};

extern const unsigned char gdwBitMasks;   // 0x0000000141D996D0

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790

// 0x00000001405D5AE0
unsigned int sub_00000001405D5AE0_GetSkillKinds(D2UnitStrc* pUnit, const AiPetState* pState, const AiPetSkillEntries* pSkills)
{
    unsigned int nKinds = 0;
    const AiPetSkillEntry* pEnd = pSkills->pEntries + pSkills->nEntries;
    for (const AiPetSkillEntry* pEntry = pSkills->pEntries; pEntry != pEnd; ++pEntry)
    {
        const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
        unsigned int nFlags = 0;
        if (!pEntry->bNoRecordFlag)
        {
            const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(nDataSet, pEntry->nSkillId);
            if (pSkillsTxt && (pSkillsTxt->nFlags27 & gdwBitMasks))
            {
                nFlags = 8;
            }
        }

        switch (pEntry->nKind)
        {
        case 4:
        case 12:
            nFlags |= 1;
            break;
        case 5:
            nFlags |= 2;
            break;
        case 7:
            nFlags |= 0x10;
            break;
        case 3:
        case 11:
            nFlags |= 4;
            break;
        case 13:
            nFlags |= 0x11;
            break;
        case 2:
            if (pState->nFlags14 & 2)
            {
                nFlags |= 0x20;
            }
            break;
        default:
            nFlags = 0;
            break;
        }

        nKinds |= nFlags;
    }

    return nKinds;
}
