// Whether the difficulty's desecrate config (0x14035E370) enables the first (bFirst) or second byte flag. Written
// from the disassembly.

struct D2DesecrateDifficultyConfigStrc
{
    unsigned char nFirst;                            // +0x00
    unsigned char nSecond;                           // +0x01
};

const D2DesecrateDifficultyConfigStrc* sub_000000014035E370(unsigned char nDataSet, unsigned char nDifficulty);   // 0x000000014035E370
// 0x000000014035B5E0
bool sub_000000014035B5E0(unsigned char nDataSet, unsigned char nDifficulty, bool bFirst)
{
    const D2DesecrateDifficultyConfigStrc* pConfig = sub_000000014035E370(nDataSet, nDifficulty);
    if (!pConfig)
        return false;
    if (bFirst)
    {
        if (!pConfig->nFirst)
            return false;
    }
    else if (!pConfig->nSecond)
    {
        return false;
    }

    return true;
}
