// 0x0000000140097E80: creates a light/visibility source from the pool (radius capped at 18 tiles), for a unit
// (its type, id and a flag bit) or a free-standing one (type 6, id -1), at the unit's tile + 4, and links it first
// in the global list; type 2 also takes a second record from its own pool.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Pool_140BC8000;
void* sub_0000000140BC8000(Pool_140BC8000* pPool);   // 0x0000000140BC8000

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    unsigned int dwUnitId;                  // 0x008
    char pad00C[0x124 - 0x00C];
    unsigned int dwFlagEx;                  // 0x124
};
struct Unit_14027E370;
int sub_000000014027E370(Unit_14027E370* pUnit);   // 0x000000014027E370
int sub_000000014027E3F0(D2UnitStrc* pUnit);   // 0x000000014027E3F0

struct Light_140097E80
{
    int nUnitType;                          // 0x00
    int nUnitId;                            // 0x04
    bool bFlag;                             // 0x08
    char pad09[3];
    int nType;                              // 0x0C
    int nX;                                 // 0x10
    int nY;                                 // 0x14
    int nRadius;                            // 0x18
    int nCurrentRadius;                     // 0x1C
    int n20;                                // 0x20
    unsigned char n24;                      // 0x24
    unsigned char nRed;                     // 0x25
    unsigned char nGreen;                   // 0x26
    unsigned char nBlue;                    // 0x27
    Light_140097E80* pNext;                 // 0x28
    int n30;                                // 0x30
    void* pExtra;                           // 0x38
};

extern _RTL_SRWLOCK g_0000000141E11A58;   // 0x0000000141E11A58
extern Pool_140BC8000 g_0000000141E119C0;   // 0x0000000141E119C0
extern _RTL_SRWLOCK g_0000000141E11AF8;   // 0x0000000141E11AF8
extern Pool_140BC8000 g_0000000141E11A60;   // 0x0000000141E11A60
extern Light_140097E80* g_0000000141EC16A8;   // 0x0000000141EC16A8
extern int g_0000000141EC5EBC;   // 0x0000000141EC5EBC

// 0x0000000140097E80
Light_140097E80* sub_0000000140097E80(D2UnitStrc* pUnit, int nType, int nRadius, int nUnused, unsigned char nRed, unsigned char nGreen, unsigned char nBlue)
{
    if (nRadius > 0)
    {
    int nTiles = nRadius < 18 ? nRadius : 18;
    ++g_0000000141EC5EBC;
    AcquireSRWLockExclusive(&g_0000000141E11A58);
    Light_140097E80* pLight = static_cast<Light_140097E80*>(sub_0000000140BC8000(&g_0000000141E119C0));
    ReleaseSRWLockExclusive(&g_0000000141E11A58);
    bool bFlag;
    if (!pUnit)
    {
        pLight->nUnitType = 6;
        pLight->nUnitId = -1;
        bFlag = false;
    }
    else
    {
        pLight->nUnitType = pUnit->dwUnitType;
        pLight->nUnitId = pUnit->dwUnitId;
        bFlag = false;
        if (pUnit->dwFlagEx & 0x200000)
            bFlag = true;
    }
    pLight->bFlag = bFlag;
    pLight->nX = ((unsigned int)sub_000000014027E370(reinterpret_cast<Unit_14027E370*>(pUnit)) >> 13) + 4;
    pLight->nY = ((unsigned int)sub_000000014027E3F0(pUnit) >> 13) + 4;
    pLight->nType = nType;
    pLight->nRadius = nTiles * 8;
    pLight->nCurrentRadius = nTiles * 8;
    pLight->nRed = nRed;
    pLight->nGreen = nGreen;
    pLight->nBlue = nBlue;
    pLight->pNext = g_0000000141EC16A8;
    pLight->n20 = 0;
    pLight->n24 = 0xFF;
    pLight->n30 = 0;
    void* pExtra = nullptr;
    if (nType == 2)
    {
        AcquireSRWLockExclusive(&g_0000000141E11AF8);
        pExtra = sub_0000000140BC8000(&g_0000000141E11A60);
        ReleaseSRWLockExclusive(&g_0000000141E11AF8);
    }
    pLight->pExtra = pExtra;
    g_0000000141EC16A8 = pLight;
    return pLight;
    }
    return nullptr;
}
