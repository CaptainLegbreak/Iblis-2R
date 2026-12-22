#include <cstdint>

struct SkillRecord_140295CA0
{
    char unk0x000[0x226];
    short nMinDamage;                       // 0x226
    unsigned char nHitShift;                // 0x228
    char unk0x229[0x1];
    short nBaseDamage;                      // 0x22A
    short nDamagePerLevel;                  // 0x22C
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

// The skill's damage at nLevel: (base + per-level x (level - 1)) << hit shift, at least the minimum << 8;
// 0 when the record is missing or has neither base nor per-level damage.
// 0x0000000140295CA0
int sub_0000000140295CA0(unsigned char nVersion, int nSkillId, int nLevel)
{
    int nDamage = 0;
    SkillRecord_140295CA0* pRecord = (SkillRecord_140295CA0*)((void*)sub_000000014006CD90(nVersion, nSkillId));
    if (pRecord && (pRecord->nBaseDamage || pRecord->nDamagePerLevel))
    {
        const int nLevels = nLevel - 1 < 0 ? 0 : nLevel - 1;
        nDamage = (pRecord->nBaseDamage + nLevels * pRecord->nDamagePerLevel) << pRecord->nHitShift;
        const int nMinimum = pRecord->nMinDamage << 8;
        if (nMinimum > nDamage)
            nDamage = nMinimum;
    }
    return nDamage;
}
