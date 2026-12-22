// Creates nCount missiles from the unit's position, each aimed with the next of four direction offsets.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct D2GameStrc;
struct D2UnitStrc;
int sub_00000001403B4750(D2GameStrc* pGame, D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001403B4750

struct D2MissileStrc
{
    unsigned int dwFlags;                   // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    int nTargetX;                           // 0x2C
    int nTargetY;                           // 0x30
    int nGFX;                               // 0x34
    int nVelocity;                          // 0x38
    int nSkill;                             // 0x3C
    int nSkillLevel;                        // 0x40
    int nLoops;                             // 0x44
    char pad48[0x70 - 0x48];
    int nInitFunc;                       // 0x70
    int nInitArg;                           // 0x74
    char pad78[0x98 - 0x78];
};
void* Create(D2GameStrc* pGame, D2MissileStrc* pMissile);   // 0x0000000140407790
// iblis: differs this unit's own view of the types; same registers and sizes

struct DirectionOffsets
{
    int aX[4];
    int aY[4];
};
extern const DirectionOffsets g_0000000141733F60 = {{0, 0, 1, -1}, {1, -1, 0, 0}};   // 0x0000000141733F60

// 0x0000000140463770
int sub_0000000140463770(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMissile, int nCount, int nSkill, int nSkillLevel)
{
    D2MissileStrc tMissile;
    memset(&tMissile, 0, sizeof(tMissile));
    tMissile.dwFlags = 3;
    tMissile.pOwner = pUnit;
    tMissile.nSkill = nSkill;
    tMissile.nSkillLevel = nSkillLevel;
    tMissile.nMissile = nMissile;
    tMissile.nInitFunc = 1;
    if (!sub_00000001403B4750(pGame, pUnit, &tMissile.nX, &tMissile.nY))
        return 0;
    for (int i = 0; i < nCount; ++i)
    {
        const unsigned int nIndex = static_cast<unsigned int>(i) & 3u;
        tMissile.nTargetX = g_0000000141733F60.aX[nIndex];
        tMissile.nTargetY = g_0000000141733F60.aY[nIndex];
        tMissile.nInitArg = i;
        Create(pGame, &tMissile);
    }
    return 1;
}
