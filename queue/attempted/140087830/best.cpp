// 0x0000000140087830: creates a light/visibility source from the pool (radius capped at 18 tiles), for a unit
// (its type, id and a flag bit) or a free-standing one (type 6, id -1), at the unit's tile + 4, and links it first
// in the global list; type 2 also takes a second record from its own pool.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Pool_140B4DC60;
void* sub_0000000140B4DC60(Pool_140B4DC60* pPool);   // 0x0000000140B4DC60

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    unsigned int dwClassId;                 // 0x004
    unsigned int dwUnitId;                  // 0x008
    char pad00C[0x124 - 0x00C];
    unsigned int dwFlagEx;                  // 0x124
};
struct Unit_140237420;
int sub_0000000140237420(Unit_140237420* pUnit);   // 0x0000000140237420
int sub_00000001402374A0(D2UnitStrc* pUnit);   // 0x00000001402374A0

struct Light_140087830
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
    Light_140087830* pNext;                 // 0x28
    int n30;                                // 0x30
    void* pExtra;                           // 0x38
};

extern _RTL_SRWLOCK g_0000000141D22818;   // 0x0000000141D22818
extern Pool_140B4DC60 g_0000000141D22780;   // 0x0000000141D22780
extern _RTL_SRWLOCK g_0000000141D228B8;   // 0x0000000141D228B8
extern Pool_140B4DC60 g_0000000141D22820;   // 0x0000000141D22820
extern Light_140087830* g_0000000141DD23D0;   // 0x0000000141DD23D0
extern int g_0000000141DDEFF4;   // 0x0000000141DDEFF4

// 0x0000000140087830
Light_140087830* sub_0000000140087830(D2UnitStrc* pUnit, int nType, int nRadius, int nUnused, unsigned char nRed, unsigned char nGreen, unsigned char nBlue)
{
    if (nRadius > 0)
    {
    int nTiles = nRadius < 18 ? nRadius : 18;
    ++g_0000000141DDEFF4;
    AcquireSRWLockExclusive(&g_0000000141D22818);
    Light_140087830* pLight = static_cast<Light_140087830*>(sub_0000000140B4DC60(&g_0000000141D22780));
    ReleaseSRWLockExclusive(&g_0000000141D22818);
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
    pLight->nX = ((unsigned int)sub_0000000140237420(reinterpret_cast<Unit_140237420*>(pUnit)) >> 13) + 4;
    pLight->nY = ((unsigned int)sub_00000001402374A0(pUnit) >> 13) + 4;
    pLight->nType = nType;
    pLight->nRadius = nTiles * 8;
    pLight->nCurrentRadius = nTiles * 8;
    pLight->nRed = nRed;
    pLight->nGreen = nGreen;
    pLight->nBlue = nBlue;
    pLight->pNext = g_0000000141DD23D0;
    pLight->n20 = 0;
    pLight->n24 = 0xFF;
    pLight->n30 = 0;
    void* pExtra = nullptr;
    if (nType == 2)
    {
        AcquireSRWLockExclusive(&g_0000000141D228B8);
        pExtra = sub_0000000140B4DC60(&g_0000000141D22820);
        ReleaseSRWLockExclusive(&g_0000000141D228B8);
    }
    pLight->pExtra = pExtra;
    g_0000000141DD23D0 = pLight;
    return pLight;
    }
    return nullptr;
}
