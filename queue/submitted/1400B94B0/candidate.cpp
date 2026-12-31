#include <intrin.h>
#pragma intrinsic(_ReturnAddress)
// The verified helper of D2Assert.h, kept in the unit so that the compiler sees which registers it leaves alone.
// 0x000000014074FF70
static __declspec(noinline) const char* FOG_GetReturnAddress()
{
    return (const char*)_ReturnAddress();
}
void FOG_DisplayHalt(int nCategory, const char* szMessage, const char* pReturnAddress, int nLine);   // 0x000000014074FB60
extern "C" [[noreturn]] void __cdecl exit(int nCode);   // 0x00000001414E7F88
#define D2_ASSERT(expr) if (!(expr)) { FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0); exit(-1); }

struct D2StatListStrc
{
    char _unk0x00[0x1C];
    int nFlags;                             // 0x1C
    char _unk0x20[0xAF0 - 0x20];
    unsigned int aStates[8];                // 0xAF0
};
struct D2SkillStrc
{
    char _unk0x00[0x14];
    unsigned int nFlags;                    // 0x14
};
struct D2SkillListStrc
{
    char _unk0x00[0x18];
    D2SkillStrc* pUsedSkill;                // 0x18
};
struct D2PathStrc;
struct D2UnitStrc
{
    int nType;                              // 0x00
    int n04;                             // 0x04
    char _unk0x08[4];
    int mode;                              // 0x0C
    char _unk0x10[0x28];
    D2PathStrc* pPath;                      // 0x38
    char _unk0x40[0x1C];
    int nCurrentFramePrecise;                             // 0x5C
    char _unk0x60[4];
    int nFrameCountPrecise;                        // 0x64
    char _unk0x68[0x20];
    D2StatListStrc* stats;                  // 0x88
    char _unk0x90[0x70];
    D2SkillListStrc* pSkills;               // 0x100
    char _unk0x108[0x1C];
    unsigned int nFlags;                    // 0x124
    unsigned int secondaryFlags;                  // 0x128
    char _unk0x12C[0x1BD - 0x12C];
    unsigned char nDataSet;                 // 0x1BD
};
static __forceinline int UNITS_GetType(const D2UnitStrc* pUnit)
{
    int nType = 6;
    if (pUnit)
        nType = pUnit->nType;
    return nType;
}
struct D2DataTablesStrc
{
    char _unk0x00[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Settings_077F30
{
    char _unk0x00[0x18];
    float f18;                              // 0x18
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
struct ModeTable_1400B94B0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
};
struct UNIT;
void* MONSTER_GetAnimRecord(UNIT* pUnit);   // 0x00000001400B8620
void sub_00000001400B2DC0(D2UnitStrc* pUnit);   // 0x00000001400B2DC0
void sub_00000001402465C0(D2UnitStrc* pUnit, float fStep, bool bArg3, int nArg4);   // 0x00000001402465C0
// iblis: differs the frame step is passed in xmm1; the definition never reads it
struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char nVersion, int nId);   // 0x00000001400670E0
void sub_0000000140238A60(D2UnitStrc* pUnit, float fStep);   // 0x0000000140238A60
struct Mover_140225790;
void sub_0000000140225790(Mover_140225790* pPath, float fStep);   // 0x0000000140225790

static __forceinline D2DataTablesStrc* DATATBLS_Get(unsigned char nDataSet)
{
    D2_ASSERT(nDataSet == 1 || nDataSet == 2 || nDataSet == 3);
    return g_aDataTables[nDataSet].pDataTables;
}
static __forceinline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    if (nState < 0 || nState >= DATATBLS_Get(pUnit->nDataSet)->nStatesTxtRecordCount)
        return false;
    D2StatListStrc* const pStats = pUnit->stats;
    if (!pStats || !(pStats->nFlags & 0x80000000))
        return false;
    if (pStats->aStates[nState >> 5] & (1u << (nState & 31)))
        return true;
    return false;
}
static __forceinline float GetFrameStep()
{
    return g_0000000141D22448->f18;
}
static __forceinline bool UNITS_IsDead(const D2UnitStrc* pUnit)
{
    return (pUnit->nFlags & 0x10000) || pUnit->mode == 0 || pUnit->mode == 12;
}
static __forceinline void StepPath(D2UnitStrc* pUnit, bool bArg)
{
    sub_00000001400B2DC0(pUnit);
    sub_00000001402465C0(pUnit, GetFrameStep(), bArg, 0);
}
static __forceinline D2SkillStrc* UNITS_GetUsedSkill(const D2UnitStrc* pUnit)
{
    return pUnit->pSkills ? pUnit->pSkills->pUsedSkill : nullptr;
}
static __forceinline int SKILLS_GetFlags(const D2SkillStrc* pSkill)
{
    return pSkill ? pSkill->nFlags : 0;
}
static __forceinline void StepSkill(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetType(pUnit) != 1)
        return;
    if (SKILLS_GetFlags(UNITS_GetUsedSkill(pUnit)) & 1)
        StepPath(pUnit, true);
}
static __forceinline void StepFrame(D2UnitStrc* pUnit, const ModeTable_1400B94B0* pTable)
{
    switch (pTable->n04)
    {
    case 0:
        sub_0000000140238A60(pUnit, GetFrameStep());
        break;
    case 1:
        if (!(pUnit->secondaryFlags & 0x8000000))
            sub_0000000140238A60(pUnit, GetFrameStep());
        break;
    case 2:
        if (pUnit->secondaryFlags & 0x8000000)
        {
            pUnit->nCurrentFramePrecise = pUnit->nFrameCountPrecise - 256;
            if (pUnit->mode == 0)
                pUnit->nFlags |= 0x20;
        }
        else
            sub_0000000140238A60(pUnit, GetFrameStep());
        break;
    case 3:
        pUnit->nCurrentFramePrecise = 256;
    }
}
static __forceinline D2PathStrc* UNITS_GetPath(const D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit->nType != 5);
    return pUnit->pPath;
}

// Moves a monster on by one frame: its path, its animation and what its mode asks for.
// Debug twin: 0x0000000140611B80
// 0x00000001400B94B0
void sub_00000001400B94B0(D2UnitStrc* pUnit)
{
    if (!pUnit || UNITS_GetType(pUnit) != 1)
        return;
    if (STATES_CheckState(pUnit, 1) && !UNITS_IsDead(pUnit))
        return;
    if (pUnit->mode >= 16)
        return;
    const ModeTable_1400B94B0* const pTable = (const ModeTable_1400B94B0*)MONSTER_GetAnimRecord((UNIT*)pUnit);
    if (!pTable)
        return;
    StepSkill(pUnit);
    switch (pTable->n00)
    {
    case 1:
        StepPath(pUnit, true);
    default:
        if (!sub_00000001400670E0(pUnit->nDataSet, (short)pUnit->n04))
            break;
        StepFrame(pUnit, pTable);
        if (D2PathStrc* const pPath = UNITS_GetPath(pUnit))
            sub_0000000140225790((Mover_140225790*)pPath, GetFrameStep());
    }
}
