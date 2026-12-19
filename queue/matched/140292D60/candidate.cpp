// Sums a per-level bonus over level bands: levels 2-8 use pValues[0], 9-16 pValues[1], 17-22 pValues[2],
// 23-28 pValues[3], and 29 and up pValues[4].
// 0x0000000140292D60
int sub_0000000140292D60(int nLevel, int* pValues)
{
    if (nLevel <= 1 || !pValues)
        return 0;

    if (nLevel > 28)
        return 7 * pValues[0] + 8 * pValues[1] + 6 * pValues[2] + 6 * pValues[3] + (nLevel - 28) * pValues[4];

    if (nLevel > 22)
        return 7 * pValues[0] + 8 * pValues[1] + 6 * pValues[2] + (nLevel - 22) * pValues[3];

    if (nLevel > 16)
        return 7 * pValues[0] + 8 * pValues[1] + (nLevel - 16) * pValues[2];

    if (nLevel > 8)
        return 7 * pValues[0] + (nLevel - 8) * pValues[1];

    return (nLevel - 1) * pValues[0];
}
