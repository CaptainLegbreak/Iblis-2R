#include "D2Assert.h"
#include <string.h>
#include <intrin.h>
#include <emmintrin.h>

struct StatList_1400CB0B0
{
    char padding[0x1C];
    int flags;                              // 0x1C
    char gap20[0xB30 - 0x20];
    unsigned int StatFlags[2];              // 0xB30
};
struct Entry_1400EF6C0
{
    int nType;                              // 0x00
    int nUnk04;                             // 0x04
    void* pUnk08;                           // 0x08
};
struct EntryVector_1400EF6C0
{
    Entry_1400EF6C0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Entry_1400EF6C0* begin() { return pData; }
    Entry_1400EF6C0* end() { return pData + nSize; }
    Entry_1400EF6C0* erase2(Entry_1400EF6C0* pWhere) { memmove(pWhere, pWhere + 1, (end() - (pWhere + 1)) * sizeof(Entry_1400EF6C0)); --nSize; return pWhere; }
    void erase(Entry_1400EF6C0* pWhere)
    {
        Entry_1400EF6C0* pNext = pWhere + 1;
        memmove(pWhere, pNext, (end() - pNext) * sizeof(Entry_1400EF6C0));
        --nSize;
    }
};
struct GfxData_1400EF6C0
{
    char unk0x00[0x28];
    EntryVector_1400EF6C0 tEntries;         // 0x28
};
struct FlagBits { unsigned int b0 : 1; unsigned int b1 : 1; unsigned int b2 : 1; unsigned int b3 : 13; unsigned int b16 : 1; unsigned int b17 : 15; };
struct Unit
{
    int type;                               // 0x00
    char pad04[0x74];
    GfxData_1400EF6C0* pGfxData;            // 0x78
    char pad80[0x08];
    StatList_1400CB0B0* stats;              // 0x88
    char gap90[0x124 - 0x90];
    union { unsigned int dwFlags; FlagBits tFlags; };                  // 0x124
    char gap128[0x1BD - 0x128];
    unsigned char tableIndex;               // 0x1BD
};

struct D2DataTablesStrc { char padding[0x2D0]; int nStatesTxtRecordCount; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct sub_00000001404757B0Unit;
struct sub_00000001400E22F0_Object;
void sub_000000014026C7B0(sub_00000001404757B0Unit* pUnit, int bKeep);   // 0x000000014026C7B0
void sub_00000001400E22F0(sub_00000001400E22F0_Object* pObject);   // 0x00000001400E22F0
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410

static __forceinline bool STATES_CheckState(Unit* pUnit, int nState)
{
    if (!pUnit)
        return false;
    switch (pUnit->type)
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    unsigned char nVersion = pUnit->tableIndex;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > nState && pUnit->stats && pUnit->stats->flags < 0 &&
           (pUnit->stats->StatFlags[nState >> 5] & (1u << (nState & 31)));
}

inline void UNITS_SetFlag(Unit* pUnit, unsigned int dwFlag, bool bSet)
{
    if (!pUnit)
        return;
    if (bSet)
        pUnit->dwFlags |= dwFlag;
    else
        pUnit->dwFlags &= ~dwFlag;
}

inline unsigned int _bittestandset2(unsigned int n) { long l = (long)n; _bittestandset(&l, 16); return (unsigned int)l; }
inline int UNITS_GetUnitType(Unit* p) { return p ? p->type : 6; }
inline unsigned int& UNITS_Flags(Unit* p) { return p->dwFlags; }
inline unsigned int UNITS_GetFlags(Unit* p) { return p ? p->dwFlags : 0; }
inline void UNITS_SetFlags(Unit* p, unsigned int n) { if (p) p->dwFlags = n; }
static __forceinline bool CheckState3(Unit* pUnit, int nState)
{
    const int nType = UNITS_GetUnitType(pUnit);
    if (nType != 0 && nType != 1 && nType != 3) return false;
    unsigned char nVersion = pUnit->tableIndex;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->nStatesTxtRecordCount > nState && pUnit->stats && pUnit->stats->flags < 0 &&
           (pUnit->stats->StatFlags[nState >> 5] & (1u << (nState & 31)));
}
inline int Keep(int n) { return _mm_cvtsi128_si32(_mm_cvtsi32_si128(n)); }
inline Unit* KeepP(Unit* p) { return (Unit*)_mm_cvtsi128_si64(_mm_cvtsi64_si128((long long)p)); }
inline void UNITS_ClearSel(Unit* p, bool b) { if (!b) UNITS_SetFlag(p, 2, false); }
inline void UNITS_Set2(Unit* p, int b) { if (p) p->tFlags.b2 = b; }
inline void UNITS_Set1(Unit* p, int b) { if (p) p->tFlags.b1 = b; }
inline void UNITS_Set16(Unit* p, int b) { if (p) p->tFlags.b16 = b; }
// Puts a unit into its dead state on the client: stops its path, marks it dead (and no longer selectable unless state 7
// is on), drops all but two kinds of its graphics entries and sets its hitpoints to 0.
// 0x00000001400EF6C0
void sub_00000001400EF6C0(Unit* pUnit)
{
    sub_000000014026C7B0((sub_00000001404757B0Unit*)pUnit, 0);
    if (pUnit) { unsigned int n = pUnit->dwFlags; n &= ~4u; n |= 0x10000; pUnit->dwFlags = Keep(n); }
    UNITS_ClearSel(pUnit, STATES_CheckState(pUnit, 7));
    D2_ASSERT(pUnit && pUnit->pGfxData);
    GfxData_1400EF6C0* pGfxData = pUnit->pGfxData;
    EntryVector_1400EF6C0& tV = pGfxData->tEntries; Entry_1400EF6C0* p = tV.begin(); while (p != tV.end()) { if (p->nType == 0 || p->nType == 0x11) ++p; else tV.erase(p); }
    sub_00000001400E22F0((sub_00000001400E22F0_Object*)pUnit);
    STATLIST_SetUnitStat(pUnit, 6, 0, 0);
}
