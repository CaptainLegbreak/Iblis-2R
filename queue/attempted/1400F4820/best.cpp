extern "C" unsigned char _BitScanForward(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanForward)

struct Unit
{
    char unk0x00[0x1BD];
    unsigned char nDataSet;                 // 0x1BD
};

struct MonsterStats
{
    char unk0x00[0xF4];
    unsigned char anDirections[16];         // 0xF4  per mode
};

struct Record_1400C5F30
{
    char unk0x00[0x1C4];
    unsigned char nDirections;              // 0x1C4
};

struct Record_140067400
{
    char unk0x00[0xD8];
    unsigned char nDirections;              // 0xD8
};

struct ModeCounters_1400CC6B0
{
    int aFirst[40];
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
MonsterStats* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150
extern ModeCounters_1400CC6B0* g_0000000141D22A88;   // 0x0000000141D22A88
Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
Record_140067400* sub_0000000140067400(unsigned char nVersion, int nId);   // 0x0000000140067400
extern float g_0000000141DEF328;   // 0x0000000141DEF328
void sub_00000001400F4690(Unit* pUnit, int nDirection, int nDirections, int nWanted, int nArg5);   // 0x00000001400F4690
extern const unsigned char g_00000001415CB1F8[8];   // 0x00000001415CB1F8
extern const unsigned char g_00000001415CB4E8[16];   // 0x00000001415CB4E8
struct DirectionRow_1400F4820
{
    int an[64];
};
extern const DirectionRow_1400F4820 g_00000001415CC510[];   // 0x00000001415CC510

inline unsigned char UNITS_GetVersion(const Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nDataSet;
}

inline int* MONMODE_GetCounters(unsigned int nClass)
{
    return g_0000000141D22A88[nClass].aFirst;
}

inline int MISSILES_GetDirections(unsigned char nVersion, int nClass)
{
    int nDirections = 1;
    Record_140067400* pRecord = sub_0000000140067400(nVersion, nClass);
    if (pRecord)
        nDirections = pRecord->nDirections;
    return nDirections;
}

inline int GFXUTIL_GetDirections(Unit* pUnit, int nType, int nClass, int nMode)
{
    if (nMode < 0)
        return 1;
    unsigned char nVersion = UNITS_GetVersion(pUnit);
    int nDirections = 1;
    switch (nType)
    {
    case 0:
        if (pUnit != sub_000000014006B290(g_PlayerIndex))
            nDirections = 8;
        else
            nDirections = 16;
        break;
    case 1:
        {
            MonsterStats* pStats = sub_0000000140067150(nVersion, nClass);
            if (pStats)
                nDirections = pStats->anDirections[nMode];
            if (nDirections == 8)
            {
                int* pCounters = MONMODE_GetCounters(nClass);
                if (pCounters && pCounters[nMode] == 0)
                    nDirections = 4;
            }
        }
        break;
    case 2:
    case 4:
        nDirections = 1;
        break;
    case 3:
        {
            Record_1400C5F30* pRecord = sub_00000001400C5F30(nVersion, nClass);
            if (pRecord)
                nDirections = pRecord->nDirections;
        }
        break;
    case 6:
        nDirections = MISSILES_GetDirections(nVersion, nClass);
        break;
    }
    return nDirections;
}

inline void GFXUTIL_ConvertDirection(unsigned int nWanted, int nDirections, unsigned int* pDirection)
{
    if (nWanted == 8)
    {
        if (nDirections == 4)
            *pDirection = g_00000001415CB1F8[*pDirection * nWanted / 64] * 64u / nWanted;
        return;
    }
    if (nWanted == 16 && nDirections == 8)
        *pDirection = g_00000001415CB4E8[*pDirection * nWanted / 64] * 64u / nWanted;
}

inline int CELFILE_GetRow(unsigned int nDirections)
{
    if (!nDirections)
        return 0;
    unsigned long nBit;
    _BitScanForward(&nBit, nDirections);
    return nBit + 1;
}

inline int CELFILE_MapDirection(unsigned int nDirection, unsigned int nDirections)
{
    return g_00000001415CC510[CELFILE_GetRow(nDirections)].an[nDirection];
}

// How many directions a unit's animation has, and which of them stands for one of the 64 of the game.
// 0x00000001400F4820
void sub_00000001400F4820(Unit* pUnit, int nType, int nClass, int nMode, unsigned int* pDirection, int* pCelDirection, int* pDirections, int nWanted, int nArg9)
{
    if (*pDirection >= 64)
    {
        *pDirections = 1;
        *pCelDirection = 0;
        return;
    }
    *pDirections = GFXUTIL_GetDirections(pUnit, nType, nClass, nMode);
    if (nArg9 != 0 && !(g_0000000141DEF328 > 0.0f))
    {
        GFXUTIL_ConvertDirection(nWanted, *pDirections, pDirection);
        sub_00000001400F4690(pUnit, *pDirection, *pDirections, nWanted, nArg9);
    }
    *pCelDirection = CELFILE_MapDirection(*pDirection, nWanted);
}
