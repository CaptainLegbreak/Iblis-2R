struct D2DesecrateDifficultyConfigStrc
{
    unsigned char pad0000[8];
    int nHeraldRollLimit;
};
const D2DesecrateDifficultyConfigStrc* sub_000000014035E370(unsigned char nDataSet, unsigned char nDifficulty); // 0x000000014035E370
// 0x000000014035BCC0
int sub_000000014035BCC0(unsigned char nDataSet, unsigned char nDifficulty)
{
    const auto* pConfig = sub_000000014035E370(nDataSet, nDifficulty);
    if (!pConfig)
        return 0;
    return pConfig->nHeraldRollLimit;
}
