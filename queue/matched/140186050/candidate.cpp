#include "D2Assert.h"

struct Object_1401B5340;
struct D2UnitStrc;
struct D2StatListStrc
{
    char p00[0x1C];
    int nFlags;                             // 0x1C
    char p20[0xAF0 - 0x20];
    unsigned int aStates[1];                // 0xAF0
};
struct D2UnitStrc
{
    int type;                               // 0x00
    int classId;                            // 0x04
    int id;                                 // 0x08
    int mode;                               // 0x0C
    void* data;                             // 0x10
    char p18[0x10];                         // 0x18
    unsigned int seedLow;                   // 0x28
    unsigned int seedHigh;                  // 0x2C
    char p30[0x10];                         // 0x30
    void* p40;                              // 0x40
    char p48[0x04];                         // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    int dwSeqSpeed;                         // 0x54
    int n58;                                // 0x58
    int nCurrentFramePrecise;               // 0x5C
    int nPreviousFramePrecise;              // 0x60
    int nFrameCountPrecise;                 // 0x64
    char p68[0x20];                         // 0x68
    D2StatListStrc* stats;                  // 0x88
    char p90[0x1BD - 0x90];                 // 0x90
    unsigned char version;                  // 0x1BD
};
struct Record_1401B7560
{
    char p00[0x140];
    short wCltMissileA;                         // 0x140
    char p142[0x190 - 0x142];
    int calc0;                              // 0x190
};
struct Tables
{
    char p00[0x298];
    int stateCount;                         // 0x298
    char p29C[0x1128 - 0x29C];
    int missileCount;                       // 0x1128
};
struct D2DataTablesSlotStrc
{
    Tables* pDataTables;                    // 0x00
    void* unused;                           // 0x08
};
struct D2MissileStrc
{
    unsigned int dwFlags;                     // 0x00
    D2UnitStrc* pOwner;                      // 0x08
    D2UnitStrc* pOrigin;                     // 0x10
    D2UnitStrc* target;                     // 0x18
    int nMissile;                            // 0x20
    int x;                                  // 0x24
    int y;                                  // 0x28
    int nTargetX;                            // 0x2C
    int nTargetY;                            // 0x30
    int gfx;                                // 0x34
    int velocity;                           // 0x38
    int nSkill;                              // 0x3C
    int nSkillLevel;                              // 0x40
    int loops;                              // 0x44
    char p48[0x14];                         // 0x48
    int nRange;                              // 0x5C
    char p60[0x08];                         // 0x60
    int context;                            // 0x68
    char p6C[0x04];                         // 0x6C
    int initializer;                        // 0x70
    int initArg;                            // 0x74
    char p78[0x20];                         // 0x78
};
static_assert(sizeof(D2MissileStrc) == 0x98, "missile descriptor");

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern int g_PlayerIndex;                       // 0x0000000141DD2314
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
int sub_0000000140180A70(D2UnitStrc* pUnit, int* pX, int* pY);   // 0x0000000140180A70
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nCalc, int nId, int nLevel);   // 0x000000014028D240
void* MISSILE_CreateClientMissile(D2MissileStrc* pMissile, int nArg);   // 0x0000000140110210
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290

inline unsigned char Version(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->version;
}

__forceinline Tables* GetTables(unsigned char v)
{
    D2_ASSERT(v >= 1 && v <= 3);
    return g_aDataTables[v].pDataTables;
}

__forceinline unsigned int* StateBits(D2StatListStrc* p)
{
    return reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(p) + 0xAF0);
}

inline int CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!pUnit)
        return 0;
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        if (nState < GetTables(pUnit->version)->stateCount)
        {
            D2StatListStrc* p = pUnit->stats;
            return p && p->nFlags < 0 &&
                (StateBits(p)[unsigned(nState) >> 5] & (1u << (unsigned(nState) & 31))) != 0;
        }
    default:
        return 0;
    }
}

inline void AnimationFrame(D2UnitStrc* pUnit, int nFrame)
{
    unsigned int value = (pUnit->n4C & 255) + (nFrame << 8);
    pUnit->n4C = value;
    pUnit->n50 = value;
}

// 0x0000000140186050
int sub_0000000140186050(D2UnitStrc* pUnit, int nSkill, int nLevel)
{
    unsigned char nVersion = Version(pUnit);
    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, nSkill);
    if (!pRecord)
        return 0;

    int nMissile = pRecord->wCltMissileA;
    if (nMissile >= 0 && nMissile < GetTables(nVersion)->missileCount)
    {
        int nX, nY;
        if (!sub_0000000140180A70(pUnit, &nX, &nY))
            return 0;
        int nRange = sub_000000014028D240(nVersion, reinterpret_cast<Object_1401B5340*>(pUnit),
            pRecord->calc0, nSkill, nLevel);
        D2MissileStrc p = {};
        p.dwFlags = 0x8020;
        p.nMissile = nMissile;
        p.pOwner = pUnit;
        p.pOrigin = pUnit;
        p.nSkill = nSkill;
        p.nSkillLevel = nLevel;
        p.nTargetX = nX;
        p.nTargetY = nY;
        p.nRange = nRange < 1 ? 1 : nRange;
        MISSILE_CreateClientMissile(&p, 0);
    }

    if (sub_000000014006B290(g_PlayerIndex) != pUnit)
    {
        if (CheckState(pUnit, 216))
        {
            if (pUnit->p40)
            {
                AnimationFrame(pUnit, 8);
                pUnit->nFrameCountPrecise = 0x700;
            }
            else
            {
                pUnit->nCurrentFramePrecise = ((pUnit->nCurrentFramePrecise >> 8) - 2) * 256;
                pUnit->nPreviousFramePrecise = pUnit->nCurrentFramePrecise;
            }
        }
    }
    return 1;
}
