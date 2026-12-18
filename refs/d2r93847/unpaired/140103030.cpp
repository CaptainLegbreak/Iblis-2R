// D2Client: spawns the level's critters (levels.txt critter columns) into a room, rolled from the room's seed. The
// client's data set comes from the local player when there is one, else from the client globals.
struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2SeedStrc
{
    unsigned int nLowSeed;                           // +0x00
    unsigned int nHighSeed;                          // +0x04
};

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

struct D2LevelsTxt
{
    char _unk0x00[0xD4];
    short wCritter[4];                               // +0xD4
    short wCritterPct[4];                            // +0xDC
    short wCritterCount[4];                          // +0xE4
};

struct D2MonStatsTxt
{
    char _unk0x00[0x65];
    unsigned char nMinGrp;                           // +0x65
    unsigned char nMaxGrp;                           // +0x66
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
const D2MonStatsTxt* DATATBLS_GetMonStatsTxtRecord(unsigned char nDataSet, int nClassId); // 0x00000001400976E0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
void sub_0000000140104090(unsigned char nDataSet, D2ActiveRoomStrc* pRoom, D2SeedStrc* pSeed, unsigned short nMonsterId);   // 0x0000000140104090
D2SeedStrc* sub_00000001402EFBF0(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFBF0
int DUNGEON_GetLevelIdFromRoom(D2ActiveRoomStrc* pRoom);   // 0x00000001402EFC10
D2LevelsTxt* DATATBLS_GetLevelsTxtRecord(unsigned char nDataFlag, int nLevelId);   // 0x000000014032C4A0
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* pSeed)
{
    const unsigned long long lSeed = 0x6AC690C5ull * pSeed->nLowSeed + pSeed->nHighSeed;
    pSeed->nLowSeed = (unsigned int)lSeed;
    pSeed->nHighSeed = (unsigned int)(lSeed >> 32);
    return (unsigned int)lSeed;
}

static __forceinline unsigned int SEED_RollLimitedRandomNumber(D2SeedStrc* pSeed, int nMax)
{
    if (nMax <= 0)
        return 0;
    if ((nMax - 1) & nMax)
        return SEED_RollRandomNumber(pSeed) % nMax;
    return SEED_RollRandomNumber(pSeed) & (nMax - 1);
}

// 0x0000000140103030
void sub_0000000140103030(D2ActiveRoomStrc* pRoom)
{
    const int nLevelId = DUNGEON_GetLevelIdFromRoom(pRoom);
    if (!nLevelId)
    {
        return;
    }

    const unsigned char nDataFlag = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())
        ? UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()))
        : sub_0000000140076010_GetClientGlobals()->nDataFlag;
    const D2LevelsTxt* pLevelsTxtRecord = DATATBLS_GetLevelsTxtRecord(nDataFlag, nLevelId);
    D2SeedStrc* pSeed = sub_00000001402EFBF0(pRoom);
    for (int i = 0; i < 4; ++i)
    {
        if (pLevelsTxtRecord->wCritter[i] < 0)
        {
            break;
        }

        if (SEED_RollRandomNumber(pSeed) % 100 < (unsigned int)pLevelsTxtRecord->wCritterPct[i])
        {
            const D2MonStatsTxt* pMonStatsTxtRecord = DATATBLS_GetMonStatsTxtRecord(nDataFlag, pLevelsTxtRecord->wCritter[i]);
            int nCount = pMonStatsTxtRecord->nMinGrp + SEED_RollLimitedRandomNumber(pSeed, pMonStatsTxtRecord->nMaxGrp - pMonStatsTxtRecord->nMinGrp);
            if (pLevelsTxtRecord->wCritterCount[i])
            {
                nCount *= pLevelsTxtRecord->wCritterCount[i];
            }

            for (; nCount > 0; --nCount)
            {
                sub_0000000140104090(nDataFlag, pRoom, pSeed, pLevelsTxtRecord->wCritter[i]);
            }
        }
    }
}
