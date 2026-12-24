// Gives a monster one more unique modifier: a unique modifier first counts the monster in its level's monster region
// (once) and marks it, then the modifier goes in the first free of its nine slots and its init callback runs.
struct MonsterData_1403E0870
{
    unsigned char pad00[0x1A];
    unsigned short nFlags1A;                // 0x1A
    unsigned char pad1C[0x20 - 0x1C];
    unsigned char aUMods[9];                // 0x20
    unsigned char pad29[0x30 - 0x29];
    unsigned int nTypeFlags;                // 0x30
    unsigned char pad34[0x74 - 0x34];
    int nRegion;                            // 0x74
};

struct Unit_1403E0870
{
    int nType;                              // 0x00
    unsigned char pad04[0x10 - 0x04];
    MonsterData_1403E0870* pMonsterData;    // 0x10
};

struct MonsterRegion_1403E0870
{
    unsigned char pad000[0x2D4];
    int nUniqueCount;                       // 0x2D4
};

struct Game_1403E0870
{
    unsigned char pad000[0x1D0];
    MonsterRegion_1403E0870* pMonsterRegions[1];   // 0x1D0
};

struct Unit;
int sub_000000014020F240(Unit* p);   // 0x000000014020F240

typedef void (*UModInit_1403E0870)(Unit_1403E0870* pUnit, int nUMod, int bUnique);
extern UModInit_1403E0870 g_0000000141574260[45];   // 0x0000000141574260

inline MonsterData_1403E0870* GetMonsterData_1403E0870(Unit_1403E0870* pUnit)
{
    if (pUnit && pUnit->nType == 1)
        return pUnit->pMonsterData;
    return nullptr;
}

inline bool CheckTypeFlag_1403E0870(MonsterData_1403E0870* pMonsterData, unsigned int nFlag)
{
    return pMonsterData && (pMonsterData->nTypeFlags & nFlag);
}

inline int GetRegion_1403E0870(Unit_1403E0870* pUnit)
{
    MonsterData_1403E0870* pMonsterData = pUnit->pMonsterData;
    if (!pMonsterData)
        return 0;
    return pMonsterData->nRegion;
}

inline bool CheckFlag_1403E0870(MonsterData_1403E0870* pMonsterData, unsigned short nFlag)
{
    return pMonsterData && (pMonsterData->nFlags1A & nFlag);
}

// 0x00000001403E0870
void sub_00000001403E0870(Game_1403E0870* pGame, Unit_1403E0870* pUnit, unsigned char nUMod, int bUnique)
{
    if (!pUnit || pUnit->nType != 1)
        return;

    MonsterData_1403E0870* pMonsterData = pUnit->pMonsterData;
    unsigned char* pUMods = nullptr;
    if (pMonsterData)
        pUMods = pMonsterData->aUMods;
    if (!pUMods)
        return;

    if (bUnique)
    {
        if (!CheckTypeFlag_1403E0870(pMonsterData, 2))
        {
            MonsterRegion_1403E0870* pRegion = pGame->pMonsterRegions[GetRegion_1403E0870(pUnit)];
            if (pRegion && !CheckFlag_1403E0870(pMonsterData, 8)
                && sub_000000014020F240(reinterpret_cast<Unit*>(pUnit)) != 2)
                ++pRegion->nUniqueCount;
        }
        if (MonsterData_1403E0870* pData = GetMonsterData_1403E0870(pUnit))
            pData->nFlags1A |= 8;
    }

    for (int i = 0; i < 9; ++i)
    {
        if (!pUMods[i])
        {
            pUMods[i] = nUMod;
            if (nUMod < 45 && g_0000000141574260[nUMod])
                g_0000000141574260[nUMod](pUnit, nUMod, bUnique);
            return;
        }
    }
}
