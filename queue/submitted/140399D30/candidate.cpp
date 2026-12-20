// iblis: std:c++17
// SUnitDmg.cpp: picks the hit class of a damage packet from its first non-zero elemental damage (cold, fire,
// lightning, poison; the starting element rotates each call), falling back to 0x10 for flag 0x2000, and merges it
// with the base hit class (0xD when none).
struct D2GameStrc;
struct D2UnitStrc;

struct D2DamageStrc
{
    unsigned int dwHitFlags;            // 0x000
    unsigned short wResultFlags;        // 0x004
    char pad006[0x20 - 0x006];
    int dwFireDamage;                   // 0x020
    char pad024[0x2C - 0x024];
    int dwLtngDamage;                   // 0x02C
    char pad030[0x34 - 0x030];
    int dwColdDamage;                   // 0x034
    int dwPoisDamage;                   // 0x038
    char pad03C[0x144 - 0x03C];
    int nEffectParam;                   // 0x144 (the hit class)
    bool bHitClassActiveSet;            // 0x148
};

struct HitClassEntry_140399D30
{
    int* pDamage;
    int nHitClass;
};

extern unsigned char g_0000000141F95A60;   // 0x0000000141F95A60

// 0x0000000140399D30
void sub_0000000140399D30(D2GameStrc* pGame, D2UnitStrc* pAttacker, D2UnitStrc* pDefender, D2DamageStrc* pDamage)
{
    if (pDamage->bHitClassActiveSet)
        return;
    int dwHitClass = pDamage->nEffectParam;
    if (dwHitClass & 0xF0)
        return;

    int nHitClass = 0;
    HitClassEntry_140399D30 hitClassTable[] =
    {
        { &pDamage->dwColdDamage, 0x30 },
        { &pDamage->dwFireDamage, 0x20 },
        { &pDamage->dwLtngDamage, 0x40 },
        { &pDamage->dwPoisDamage, 0x50 },
        { &pDamage->dwColdDamage, 0x30 },
        { &pDamage->dwFireDamage, 0x20 },
        { &pDamage->dwLtngDamage, 0x40 },
        { &pDamage->dwPoisDamage, 0x50 },
    };

    int nIndex = g_0000000141F95A60++ % 4;
    for (int i = nIndex; i < nIndex + 4; ++i)
    {
        if (*hitClassTable[i].pDamage > 0)
        {
            nHitClass = hitClassTable[i].nHitClass;
            break;
        }
    }

    if (!nHitClass && (pDamage->wResultFlags & 0x2000))
        nHitClass = 0x10;

    if (!dwHitClass)
        dwHitClass = 0xD;

    pDamage->nEffectParam = nHitClass | dwHitClass;
}
