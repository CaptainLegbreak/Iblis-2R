#include <cstdint>

struct Record_140294980
{
    char pad000[0x1C8];         // 0x000
    int nMin;                   // 0x1C8
    int nMax;                   // 0x1CC
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

// Scales a record's min..max range by level with diminishing returns: min + (110*lvl/(lvl+6)) percent of the
// range, capped at max; 0 without a record or for a level below 1.
// 0x0000000140294980
int sub_0000000140294980(unsigned char nType, int nLevel, int nId)
{
    const Record_140294980* pRecord = (const Record_140294980*)((void*)sub_000000014006CD90(nType, nId));
    if (!pRecord || nLevel <= 0)
        return 0;
    int nMax = pRecord->nMax;
    int nMin = pRecord->nMin;
    int nValue = nMin + 110 * nLevel / (nLevel + 6) * (nMax - nMin) / 100;
    if (nValue > nMax)
        nValue = nMax;
    return nValue;
}
