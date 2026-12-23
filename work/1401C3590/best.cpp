#include "D2Assert.h"

struct PointU_14028BD30
{
    unsigned int x;
    unsigned int y;
};
struct PointI_14028BD30
{
    int x;
    int y;
};
struct Mover_14026C0B0;
struct Path
{
    PointU_14028BD30 point;
};
struct Skill_1401C3590
{
    char a[0x20];
    int nCounter;                               // 0x20
    unsigned int nTimer;                        // 0x24
};
struct SkillList_1401C3590
{
    char a[0x18];
    Skill_1401C3590* pUsed;                     // 0x18
};
struct D2UnitStrc
{
    int type, cls, id, mode;
    void* data;
    char a18[0x10];
    unsigned int seedLow, seedHigh;
    char a30[8];
    Path* path;                                 // 0x38
    char a40[0xC];
    unsigned int frame, frameCopy, seqSpeed;
    int counter, current, previous, frameCount;
    char a68[0x98];
    SkillList_1401C3590* pHolder;               // 0x100
    char a108[0x1C];
    unsigned int dwFlagEx;                      // 0x124
    int a128, dwOwnerGUID;                      // 0x12c
    char a130[0x8D];
    unsigned char tableIndex;                   // 0x1bd
};
struct Record_1401B7560
{
    char a[0x31];
    unsigned char monAnim;
    char a32[0x52];
    int auraRange;
    char a88[0xB8];
    short missileA, missileB;                   // 0x140, 0x142
    char a144[0x28];
    int clientCalc;
};
struct Tables_1401C3590
{
    char a[0x1160];
    int missileCount;                           // 0x1160
};
struct D2DataTablesSlotStrc
{
    Tables_1401C3590* pDataTables;
    void* unused;
};
struct Settings_077F30
{
    char pad00[8];
    unsigned int nTime;                         // 0x08
};

Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nSkillId);   // 0x000000014006CD90
int sub_00000001401B7730(D2UnitStrc* pUnit, int* pX, int* pY);   // 0x00000001401B7730
void sub_00000001401C3300(D2UnitStrc* pUnit, int nMissile, int* pTable, int nX, int nY, int nSkillId, int nLevel, bool bFlag, int nCounter);   // 0x00000001401C3300
void sub_000000014026C0B0(Mover_14026C0B0* pMover, float fDirection);   // 0x000000014026C0B0
void sub_000000014028BD30(PointU_14028BD30 from, PointU_14028BD30 to, PointI_14028BD30* pStep, unsigned int* pDirection);   // 0x000000014028BD30
extern int g_000000014171F938[];   // 0x000000014171F938
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern D2DataTablesSlotStrc g_0000000141E14C40[];   // 0x0000000141E14C40

inline unsigned char Version(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->tableIndex;
}

inline Tables_1401C3590* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141E14C40[nVersion].pDataTables;
}

inline unsigned int Roll(D2UnitStrc* pUnit)
{
    unsigned long long nValue = 0x6ac690c5ull * pUnit->seedLow + pUnit->seedHigh;
    pUnit->seedLow = static_cast<unsigned int>(nValue);
    pUnit->seedHigh = static_cast<unsigned int>(nValue >> 32);
    return static_cast<unsigned int>(nValue);
}

inline void Direction(Path* pPath, int nX, int nY)
{
    PointU_14028BD30 tTo{static_cast<unsigned int>(nX) << 16 | 0x8000u, static_cast<unsigned int>(nY) << 16 | 0x8000u};
    PointU_14028BD30 tFrom = *reinterpret_cast<PointU_14028BD30*>(pPath);
    PointI_14028BD30 tStep;
    unsigned int nDirection;
    sub_000000014028BD30(tFrom, tTo, &tStep, &nDirection);
    sub_000000014026C0B0(reinterpret_cast<Mover_14026C0B0*>(pPath), static_cast<float>(static_cast<unsigned char>(nDirection)));
}

// 0x00000001401C3590
int sub_00000001401C3590(D2UnitStrc* pUnit, int nSkillId, int nLevel)
{
    D2_ASSERT(pUnit);
    SkillList_1401C3590* pHolder = pUnit->pHolder;
    if (!pHolder)
        return 0;
    Skill_1401C3590* pSkill = pHolder->pUsed;
    if (!pSkill)
        return 0;
    if (pSkill->nTimer > g_0000000141E11688->nTime)
        return 0;

    const unsigned char nVersion = Version(pUnit);
    Record_1401B7560* pRecord = sub_000000014006CD90(nVersion, nSkillId);
    if (!pRecord)
        return 0;
    int nMissile = pRecord->missileA;
    if (nMissile < 0 || nMissile >= GetTables(nVersion)->missileCount)
        return 0;
    const int nFallbackMissile = pRecord->missileB;

    int nX, nY;
    if (!sub_00000001401B7730(pUnit, &nX, &nY))
        return 0;
    D2_ASSERT(pUnit->type != 5);
    if (pUnit->path)
        Direction(pUnit->path, nX, nY);

    if (nFallbackMissile > 0 && (Roll(pUnit) & 1))
        nMissile = nFallbackMissile;

    sub_00000001401C3300(pUnit, nMissile, g_000000014171F938, nX, nY, nSkillId, nLevel, false, pSkill->nCounter);
    pSkill->nCounter++;
    pSkill->nTimer = g_0000000141E11688->nTime + 0x78;
    return 1;
}
