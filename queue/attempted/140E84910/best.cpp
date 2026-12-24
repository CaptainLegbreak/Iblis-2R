// Reorders three ints from one axis frame to another. Each frame is one of the oriented-axis rows (1-based axis
// numbers, sign ignored); for the first four frames a precomputed pair of source slots per (from, to) pair is used,
// otherwise the permutation is built from the two rows.
#pragma intrinsic(abs)
extern "C" int abs(int n);

struct sub_0000000140F7F840_Row
{
    int nValue;     // 0x00
    int nUnused04;  // 0x04
    int nUnused08;  // 0x08
};

extern sub_0000000140F7F840_Row g_0000000141C37830[];   // 0x0000000141C37830
extern const unsigned char g_00000001415E6920[16][2];   // 0x00000001415E6920

struct Int3_0000000140E84910
{
    int nX;   // 0x00
    int nY;   // 0x04
    int nZ;   // 0x08
};

// 0x0000000140E84910
Int3_0000000140E84910 sub_0000000140E84910(int nFrom, int nTo, const int* pSource)
{
    int nX;
    int nY;
    int nZ;
    if (nFrom < 4 && nTo < 4)
    {
        const unsigned char* pSlots = g_00000001415E6920[nFrom * 4 + nTo];
        nZ = pSource[pSlots[1]];
        nY = pSource[pSlots[0]];
        nX = pSource[0];
    }
    else
    {
        sub_0000000140F7F840_Row tFrom = g_0000000141C37830[nFrom];
        sub_0000000140F7F840_Row tTo = g_0000000141C37830[nTo];
        unsigned int nFrom0 = abs(tFrom.nValue) - 1;
        unsigned int nFrom1 = abs(tFrom.nUnused04) - 1;
        unsigned int nFrom2 = abs(tFrom.nUnused08) - 1;
        unsigned int nTo0 = abs(tTo.nValue) - 1;
        unsigned int nTo1 = abs(tTo.nUnused04) - 1;
        unsigned int nTo2 = abs(tTo.nUnused08) - 1;
        unsigned int aSlots[3];
        aSlots[nTo0] = nFrom0;
        aSlots[nTo1] = nFrom1;
        aSlots[nTo2] = nFrom2;
        nZ = pSource[aSlots[2]];
        nY = pSource[aSlots[1]];
        nX = pSource[aSlots[0]];
    }
    Int3_0000000140E84910 tResult;
    tResult.nZ = nZ;
    tResult.nY = nY;
    tResult.nX = nX;
    return tResult;
}
