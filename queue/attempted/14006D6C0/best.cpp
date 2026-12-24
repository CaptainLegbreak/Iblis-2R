// iblis: tls:exe
#include "D2Assert.h"

extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));

typedef unsigned char uint8_t;

struct Record_1401B7560
{
    char unk0x00[0x27];
    unsigned char nFlags27;                 // 0x27
    char unk0x28[0x2EC - 0x28];
};
struct D2DataTablesStrc
{
    char unk0x00[0x11E8];
    Record_1401B7560* pRecords_11E8;        // 0x11E8
    unsigned long long nRecords_11F0;       // 0x11F0
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390
// The same function where the link inlined it.
__forceinline Record_1401B7560* GetSkillsTxtRecord(uint8_t nVersion, int nId)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    if (nId >= 0)
    {
        D2DataTablesStrc* pDataTables = g_aDataTables[nVersion].pDataTables;
        if ((unsigned long long)nId < pDataTables->nRecords_11F0)
            return &pDataTables->pRecords_11E8[nId];
    }
    return nullptr;
}

struct D2SkillsTxt
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc
{
    D2SkillsTxt* pSkillsTxt;                // 0x00
};
struct D2SkillListStrc
{
    D2SkillStrc* pFirstSkill;               // 0x00
    D2SkillStrc* pLeftSkill;                // 0x08
    D2SkillStrc* pRightSkill;               // 0x10
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    int dwUnitId;                           // 0x08
    char unk0x0C[0x100 - 0x0C];
    D2SkillListStrc* pSkills;               // 0x100
    char unk0x108[0x1BD - 0x108];
    unsigned char nVersion;                 // 0x1BD
};
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
D2UnitStrc* sub_000000014006B290(int nId);   // 0x000000014006B290
int sub_00000001400F5790(int nUnitId);   // 0x00000001400F5790
int sub_00000001400D2430(int nUnitId, int nOtherId);   // 0x00000001400D2430
int sub_0000000140125140(int nSlot);   // 0x0000000140125140

void sub_00000001400BD860();   // 0x00000001400BD860
// iblis: differs the registry's constructor; LTCG folded its constant this, so the call passes nothing
void sub_00000001415206A0();   // 0x00000001415206A0

struct Registry_1400BD800
{
    // Whether an id is one of the controller's own actions, not a skill.
    bool IsAction(int nId) const { return (nId >= 0x165 && nId <= 0x16C) || nId == 0x172; }
    void* pData[4];
};
Registry_1400BD800* sub_00000001400BD800();   // 0x00000001400BD800

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
// non-original: the guard of a function-local static, spelled out as the compiler writes it (0x1400BD800 has the plain static). The
// plain static was tried and isn't equal: the compiler moves the block behind the guard, which stands in a loop here, to the end.
// The footer stands in a namespace, because under both plain names the compiler does the same with this form.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern int g_0000000141E8BDD8;   // 0x0000000141E8BDD8
// 0x1400BD800 where the link inlined it: makes the registry on the first call. Its address isn't used here.
__forceinline void MakeRegistry()
{
    if (g_0000000141E8BDD8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141E8BDD8);
        if (g_0000000141E8BDD8 == -1)
        {
            sub_00000001400BD860();
            atexit(sub_00000001415206A0);
            crt::_Init_thread_footer(&g_0000000141E8BDD8);
        }
    }
}

inline int IsPartySkill(Record_1401B7560* p) { return p && (p->nFlags27 & 4); }
inline bool IsPartySkill2(Record_1401B7560* p) { if (!p) return false; return (p->nFlags27 >> 1) & 1; }
inline unsigned char GetUnitVersion(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

// The data tables' version of the player, or of the game when there is no player yet.
__forceinline unsigned char GetPlayerVersion()
{
    return sub_000000014006B290(g_PlayerIndex) ? GetUnitVersion(sub_000000014006B290(g_PlayerIndex)) : g_0000000141C78ABF;
}

__forceinline int IsControllerPartySkill(int nSkillId)
{
    Registry_1400BD800* pRegistry = sub_00000001400BD800();
    if (nSkillId != -1)
    {
        const unsigned char nPlayerVersion = GetPlayerVersion();
        if (!sub_00000001400BD800()->IsAction(nSkillId))
        {
            Record_1401B7560* pRecord = sub_0000000140067390(nPlayerVersion, nSkillId);
            if (IsPartySkill(pRecord)) return 1;
        }
    }
    else
    {
        const unsigned char nPlayerVersion = GetPlayerVersion();
        for (int i = 0; i < 16; ++i)
        {
            const int nId = sub_0000000140125140(i);
            MakeRegistry();
            if (nId != -1 && !pRegistry->IsAction(nId))
            {
                Record_1401B7560* pRecord = GetSkillsTxtRecord(nPlayerVersion, nId);
                if (pRecord && (pRecord->nFlags27 & 4))
                    return 1;
            }
        }
    }
    return 0;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->dwUnitType;
}

// Whether a unit may use one of its skills on a player or pet of its own party; with a controller all bound skills are looked at
// (CUNIT_IsTargetBlocked, 0x00464F70 in 1.14d).
// 0x000000014006D6C0
int sub_000000014006D6C0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkillId)
{
    int bEnabled = 0;
    const unsigned char nVersion = !pUnit ? 0 : pUnit->nVersion;
    if (pUnit && pTarget)
    {
    const int nUnitType = UNITS_GetUnitType(pUnit);
    if (!nUnitType || UNITS_GetUnitType(pTarget) == 0 || UNITS_GetUnitType(pTarget) == 1)
    {
        if (!g_0000000141DCF25F)
        {
            if (nSkillId != -1)
            {
                Record_1401B7560* pRecord = GetSkillsTxtRecord(nVersion, nSkillId);
                if (pRecord && (pRecord->nFlags27 & 4))
                    bEnabled = 1;
            }
            else
            {
                D2SkillStrc* pSkill = pUnit->pSkills->pLeftSkill;
                if (pSkill)
                {
                    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, pSkill->pSkillsTxt->nSkillId);
                    if (pRecord && (pRecord->nFlags27 & 4))
                        bEnabled = 1;
                }
                pSkill = pUnit->pSkills->pRightSkill;
                if (pSkill)
                {
                    Record_1401B7560* pRecord = sub_0000000140067390(nVersion, pSkill->pSkillsTxt->nSkillId);
                    if (pRecord && (pRecord->nFlags27 & 4))
                        bEnabled = 1;
                }
            }
        }
        else
        {
            bEnabled |= IsControllerPartySkill(nSkillId);
        }
        if (bEnabled)
        {
            int nTargetId = pTarget->dwUnitId;
            if (pTarget->dwUnitType == 1)
            {
                nTargetId = sub_00000001400F5790(nTargetId);
                if (nTargetId == -1)
                    return 0;
            }
            if (sub_00000001400D2430(pUnit->dwUnitId, nTargetId))
                return 1;
        }
    }
    }
    return 0;
}
