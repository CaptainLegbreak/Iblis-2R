// 0x0000000140575600  Source/D2Game/Skills/SkillDruid.cpp
// Adapted from Iblis-Codex SKILLS_SrvDo145_PeriodicAreaDamage (1.14d, Source/D2Game/SKILLS/SkillDruid.cpp) and D2MOO
// (MIT): each pulse of a lasting area skill (Hurricane, Armageddon) re-arms its active-state event every param4
// frames and damages everything in its aura range, until the caster loses the state or (unless the skill allows it)
// enters town.
#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2StatListStrc;
struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2SkillsTxt
{
    char _unk0x00[0x25];
    unsigned char nFlags25;                          // +0x25
    char _unk0x26[0x4A];
    unsigned int dwAuraFilter;                       // +0x70
    char _unk0x74[0x10];
    unsigned int dwAuraRangeCalc;                    // +0x84
    char _unk0x88[0x18];
    short nAuraSourceState;                          // +0xA0
    char _unk0xA2[0xE4];
    unsigned short wResultFlags;                     // +0x186
    unsigned int dwHitFlags;                         // +0x188
    char _unk0x18C[0x38];
    int n1C4;                                     // +0x1C4
};

struct D2OptionalAreaStrc
{
    D2OptionalAreaStrc() : bHasValue(false) {}

    void* pBegin;                                    // +0x00
    void* pEnd;                                      // +0x08
    void* pCapacity;                                 // +0x10
    bool bHasValue;                                  // +0x18
};

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator(); // 0x00000001412063C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    union
    {
        unsigned char aInlineData[0x28];
        unsigned long long nTaggedObject;
    };

    __forceinline DamageCallbackStorage() : aInlineData{}
    {
        nTaggedObject = 1;
    }

    __forceinline DamageCallbackObject* GetObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (auto* pObject = GetObject())
        {
            pObject->~DamageCallbackObject();
            if (nTaggedObject & 1)
            {
                DamageAllocator* const pAllocator = FOG_GetAllocator();
                const auto pfFree = pAllocator->pVTable->pfFree;
                auto* const pAllocation = GetObject();
                pfFree(pAllocator, pAllocation);
            }
            nTaggedObject = 1;
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageList
{
    DamageListEntry* pData;
    unsigned long long nSize;
    long long nCapacity;
    DamageListEntry aInline[16];

    __forceinline DamageList()
        : pData(aInline), nSize(0), nCapacity(-9223372036854775807LL + 15) {}

    __forceinline ~DamageList()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            DamageAllocator* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

struct D2DamageStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int _unk0x08[4];
    int nTickCount;                                  // +0x18  (dwPhysDamage in Iblis-Codex; the verified tree's name)
    int dwEnDmgPct;                                  // +0x1C
    int _unk0x20[3];
    int dwLtngDamage;                                // +0x2C
    int _unk0x30[4];
    DamageList damageList;
    int _unk0x118[11];
    int nEffectParam;                                // +0x144  (dwHitClass in Iblis-Codex; the verified tree's name)
    bool bEffectEnabled;                             // +0x148
    unsigned char nConvType;                         // +0x149
    char _unk0x14A[0x2];
    int dwConvPct;                                   // +0x14C
    int _unk0x150[2];
    DamageCallbackStorage callback;
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

extern const unsigned int gdwBitMasks[32];   // 0x0000000141D996D0

const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkill);   // 0x0000000140097790
int sub_00000001402141A0(unsigned char nDataSet);   // 0x00000001402141A0
int STATES_CheckState(D2UnitStrc* pUnit, int nState);   // 0x00000001403351B0
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014034B440
int DUNGEON_IsRoomInTown(D2ActiveRoomStrc* pRoom);   // 0x00000001402F0750
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
int sub_00000001402F7920_Forward(D2UnitStrc* pUnit, void* pStatList);   // 0x00000001402F7920
void sub_00000001402F4180(unsigned char nDataSet, D2StatListStrc* pStatList);   // 0x00000001402F4180
void STATES_ToggleState(D2UnitStrc* pUnit, int nState, int bSet);   // 0x00000001403354C0
void EVENT_DeleteEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nArg);   // 0x000000014048B890
int sub_00000001403B5160(unsigned char nDataSet, D2UnitStrc* pUnit, unsigned int nCalc, int nSkillId, int nLevel);   // 0x00000001403B5160
int GetUnitCastId(D2UnitStrc* pUnit);   // 0x000000014034B6C0
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nFrame, int nArg5, int nArg6, int nArg7);   // 0x000000014048B720
void sub_0000000140438090(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140438090
void sub_0000000140437D00(D2UnitStrc* pUnit, D2DamageStrc* pDamage, int nSkillId, int nSkillLevel);   // 0x0000000140437D00
void sub_0000000140437820(D2GameStrc* pGame, D2UnitStrc* pUnit, int nX, int nY, int nRange, D2DamageStrc* pDamage, int nArg7, const D2OptionalAreaStrc& tArea);   // 0x0000000140437820

inline int SKILLS_GetParam4(unsigned char nDataSet, int nSkillId)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataSet, nSkillId);
    return !pSkillsTxtRecord ? 0 : pSkillsTxtRecord->n1C4;
}

// 0x0000000140575600
int SKILLS_SrvDo145_PeriodicAreaDamage(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(pGame->nDataSet, nSkillId);
    if (pSkillsTxtRecord)
    {
#line 1204 "D2Game\\src\\Skills\\SkillDruid.cpp"
        D2_ASSERT(nSkillId > 0 && nSkillLevel > 0);
        if (nSkillId >= 0 && nSkillLevel > 0 && pSkillsTxtRecord->nAuraSourceState >= 0 && pSkillsTxtRecord->nAuraSourceState < sub_00000001402141A0(pGame->nDataSet)
            && STATES_CheckState(pUnit, pSkillsTxtRecord->nAuraSourceState))
        {
            if (!(pSkillsTxtRecord->nFlags25 & static_cast<unsigned char>(gdwBitMasks[0])))
            {
                D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
                if (pRoom && DUNGEON_IsRoomInTown(pRoom))
                {
                    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, pSkillsTxtRecord->nAuraSourceState);
                    if (pStatList)
                    {
                        sub_00000001402F7920_Forward(pUnit, pStatList);
                        sub_00000001402F4180(pGame->nDataSet, pStatList);
                    }

                    STATES_ToggleState(pUnit, pSkillsTxtRecord->nAuraSourceState, 0);
                    EVENT_DeleteEvent(pGame, pUnit, 5, nSkillId);
                    return 0;
                }
            }

            const int nRange = sub_00000001403B5160(pGame->nDataSet, pUnit, pSkillsTxtRecord->dwAuraRangeCalc, nSkillId, nSkillLevel);
            if (nRange > 0)
            {
                const int nFrame = SKILLS_GetParam4(pGame->nDataSet, nSkillId) + pGame->dwGameFrame;
                EVENT_DeleteEvent(pGame, pUnit, 5, nSkillId);
                EVENT_SetEvent(pGame, pUnit, 5, nFrame, nSkillId, nSkillLevel, GetUnitCastId(pUnit));

                D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
                if (!pRoom || DUNGEON_IsRoomInTown(pRoom))
                {
                    return 0;
                }

                D2DamageStrc damage = {};
                sub_0000000140438090(pUnit, &damage, nSkillId, nSkillLevel);
                sub_0000000140437D00(pUnit, &damage, nSkillId, nSkillLevel);
                damage.wResultFlags |= pSkillsTxtRecord->wResultFlags;
                damage.dwHitFlags |= pSkillsTxtRecord->dwHitFlags;
                sub_0000000140437820(pGame, pUnit, 0, 0, nRange, &damage, pSkillsTxtRecord->dwAuraFilter, D2OptionalAreaStrc());
                return 1;
            }
        }
    }

    EVENT_DeleteEvent(pGame, pUnit, 5, nSkillId);
    return 0;
}
