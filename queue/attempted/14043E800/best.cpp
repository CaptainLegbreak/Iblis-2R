#include "D2Assert.h"
struct D2SkillStrc
{
    char pad00[0x40];
    int nSkillLevel;                        // 0x40
    char pad44[0x4C - 0x44];
    int nOwnerGUID;                         // 0x4C
};
struct D2UnitStrc
{
    char pad000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x14E0];
    int* pMaxLevel;                         // 0x14E0
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnk; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
int sub_000000014024B130(D2UnitStrc* pUnit, D2SkillStrc* pSkill, int nFlags);   // 0x000000014024B130
struct Record_14043E800
{
    char pad00[0x4C];
    int nValue;                             // 0x4C
};
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int Cap(D2DataTablesStrc* p) { return *p->pMaxLevel; }
inline int Cap2(D2UnitStrc* p) { return *DATATBLS_GetDataTables(p->nItemsTxtVersion)->pMaxLevel; }
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
inline int Clamp(int n, int lo, int hi) { if (n < lo) return lo; if (n > hi) return hi; return n; }
inline const int& Min(const int& a, const int& b) { return a < b ? a : b; }
inline const int& Max(const int& a, const int& b) { return a > b ? a : b; }
inline int Clamp2(const int& n, const int& lo, const int& hi) { return n < lo ? lo : (hi < n ? hi : n); }
inline int Clamp3(int n, int lo, const int& hi) { n = n > lo ? n : lo; return n < hi ? n : hi; }
inline int GetSkillLevel_14043E800(D2UnitStrc* pUnit, D2SkillStrc* pSkill)
{
    int nResult = 1;
    if (pUnit)
    {
        if (pSkill)
        {
            int nLevel = pSkill->nSkillLevel;
            if (pSkill->nOwnerGUID == -1)
                nLevel += sub_000000014024B130(pUnit, pSkill, 0);
            D2DataTablesStrc* pTables = DATATBLS_GetDataTables(pUnit->nItemsTxtVersion);
            nResult = 0; if (nLevel > 0) nResult = nLevel; if (nResult < *pTables->pMaxLevel) return nResult; return *pTables->pMaxLevel;
        }
        else
            nResult = 0;
    }
    return nResult;
}

// A third of the record's value and half the skill's level, at least one.
// 0x000000014043E800
int sub_000000014043E800(void* pUnused, D2UnitStrc* pUnit, D2SkillStrc* pSkill, Record_14043E800** ppRecord)
{
    const int nLevel = GetSkillLevel_14043E800(pUnit, pSkill);
    const int nResult = (*ppRecord)->nValue / 3 + nLevel / 2;
    return nResult > 1 ? nResult : 1;
}
