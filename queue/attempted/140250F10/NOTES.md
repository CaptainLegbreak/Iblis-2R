
## 2r-8hy5 (claude), 2026-12-14 05:20:07

Looks up an entry (sub_140250C10 on the table at +0x30, or +0xE8 when the int at +0x1C is negative) and returns its value at +4, raised to Info->nMinimum << Info->nShift when Info flag 2 is set, +0x1C < 0, the mode object at +0xE0 exists with mode 0 or 1, and the value is below the minimum. Logic matches; the only difference is the mode test: the original compares the mode word with 0 and with 1 as two memory compares, our compiler folds it into one unsigned range check (cmp 1; ja), 120 vs 125 bytes. Tried int, an enum, the pointer load inside a nested if, and a switch helper (worse). Family: range-check fold.

## 2r-lanes0709-esk (esk), 2026-12-16 20:52:32

Fresh round: actual Codex STATLIST_GetTotalStat body uses null-safe UNITS_IsType(owner,player) OR monster. Boolean and int IsType helpers still fold to120B range test. Null-safe GetType returning absent-unit sentinel6 instead produces126B, preserving two tests but CSEs field into EDX; original125B compares memory independently. Positive/negative early-null-return variants and nested minimum test inert. No volatile/fake calls or duplicated stores used.

```cpp
struct Table_140250F10
{
    char _unk0x00[0xB8];
};

struct Entry_140250F10
{
    int n00;
    int nValue;                     // 0x04
};

enum Mode_140250F10_Kind
{
    MODE_140250F10_0 = 0,
    MODE_140250F10_1 = 1,
};

struct Mode_140250F10
{
    Mode_140250F10_Kind nMode;      // 0x00
};

struct Owner_140250F10
{
    char _unk0x00[0x1C];
    int nFlags;                     // 0x1C
    char _unk0x20[0x10];
    Table_140250F10 tPrimary;       // 0x30
    Table_140250F10 tSecondary;     // 0xE8
};

struct Info_140250F10
{
    char _unk0x00[5];
    unsigned char nFlags;           // 0x05
    char _unk0x06[0x0E];
    unsigned char nShift;           // 0x14
    char _unk0x15[0x13];
    int nMinimum;                   // 0x28
};

Entry_140250F10* sub_0000000140250C10(Table_140250F10* pTable, int nKey);   // 0x0000000140250C10

// Null-safe unit-type accessor; type 6 is the game's absent-unit sentinel.
static inline int GetType(const Mode_140250F10* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nMode;
}

// 0x0000000140250F10
int sub_0000000140250F10(Owner_140250F10* pOwner, int nKey, Info_140250F10* pInfo)
{
    Entry_140250F10* pEntry = sub_0000000140250C10(pOwner->nFlags < 0 ? &pOwner->tSecondary : &pOwner->tPrimary, nKey);
    if (!pEntry)
        return 0;
    int nValue = pEntry->nValue;
    if (pInfo && (pInfo->nFlags & 2) && pOwner->nFlags < 0)
    {
        Mode_140250F10* pMode = *(Mode_140250F10**)((char*)pOwner + 0xE0);
        if ((GetType(pMode) == 0 || GetType(pMode) == 1))
        {
            if (nValue < pInfo->nMinimum)
                nValue = pInfo->nMinimum << pInfo->nShift;
        }
    }
    return nValue;
}

```

## 2r-mkh0 (esk), 2026-12-19 02:41:33

Fresh round: actual Codex STATLIST_GetTotalStat body uses null-safe UNITS_IsType(owner,player) OR monster. Boolean and int IsType helpers still fold to120B range test. Null-safe GetType returning absent-unit sentinel6 instead produces126B, preserving two tests but CSEs field into EDX; original125B compares memory independently. Positive/negative early-null-return variants and nested minimum test inert. No volatile/fake calls or duplicated stores used.

```cpp
struct Table_140250F10
{
    char _unk0x00[0xB8];
};

struct Entry_140250F10
{
    int n00;
    int nValue;                     // 0x04
};

enum Mode_140250F10_Kind
{
    MODE_140250F10_0 = 0,
    MODE_140250F10_1 = 1,
};

struct Mode_140250F10
{
    Mode_140250F10_Kind nMode;      // 0x00
};

struct Owner_140250F10
{
    char _unk0x00[0x1C];
    int nFlags;                     // 0x1C
    char _unk0x20[0x10];
    Table_140250F10 tPrimary;       // 0x30
    Table_140250F10 tSecondary;     // 0xE8
};

struct Info_140250F10
{
    char _unk0x00[5];
    unsigned char nFlags;           // 0x05
    char _unk0x06[0x0E];
    unsigned char nShift;           // 0x14
    char _unk0x15[0x13];
    int nMinimum;                   // 0x28
};

Entry_140250F10* sub_0000000140250C10(Table_140250F10* pTable, int nKey);   // 0x0000000140250C10

// Null-safe unit-type accessor; type 6 is the game's absent-unit sentinel.
static inline int GetType(const Mode_140250F10* pUnit)
{
    if (!pUnit)
        return 6;
    return pUnit->nMode;
}

// 0x0000000140250F10
int sub_0000000140250F10(Owner_140250F10* pOwner, int nKey, Info_140250F10* pInfo)
{
    Entry_140250F10* pEntry = sub_0000000140250C10(pOwner->nFlags < 0 ? &pOwner->tSecondary : &pOwner->tPrimary, nKey);
    if (!pEntry)
        return 0;
    int nValue = pEntry->nValue;
    if (pInfo && (pInfo->nFlags & 2) && pOwner->nFlags < 0)
    {
        Mode_140250F10* pMode = *(Mode_140250F10**)((char*)pOwner + 0xE0);
        if ((GetType(pMode) == 0 || GetType(pMode) == 1))
        {
            if (nValue < pInfo->nMinimum)
                nValue = pInfo->nMinimum << pInfo->nShift;
        }
    }
    return nValue;
}

```

# Fresh-owner unsigned UnitType representation hypothesis, negative

Full actual StatsEx.cpp467 TotalStat source and all earlier int/enum/IsType/nullable/CSE trials fully read. New exact2D5790 uses unsigned Unit.type +unsigned nullableType sentinel6 and emits two memory compares in its player/monster assertion. D2MOO Units.h114 supports uint32 field (Codex D2Structs.h117 saysint); this is explicitly labelled bit-preserving matching representation, not exclusive original source claim.

One new source hypothesis, two compiler launches including stale-compatible-prototype annotation/unusedenum cleanup. Both126B/native125; identical cachedEDX type comparison residue to older int nullable helper. Dry is clean after truthful Table/Entry prefix comment; enum nowremoved asunused. Context-specific exact2D5790 mechanism DOES NOT transfer. No broader range/RA/nullable-orientation grammar repeated, no qualifiers/barriers/fakeuses/extra reads/flags/padding/omittedarguments. All inputs/lookup/minimum semantics unchanged. No EQUAL claim. Do not replay unsignednullable family forEA0/F10 without independentnewsource evidence.
