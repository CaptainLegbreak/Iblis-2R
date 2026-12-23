// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"
#include <emmintrin.h>

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};

struct DamageCallbackStorage
{
    unsigned long long nTaggedObject;       // 0x00
    char aInlineData[0x20];                 // 0x08

    __forceinline DamageCallbackStorage()
    {
        // Two zeros of their own registers in the original: this spelling gives them, whatever the source had.
        nTaggedObject = 1;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData), _mm_set_epi64x(0, 0));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData + 0x10), _mm_set_epi32(0, 0, 0, 0));
    }

    __forceinline DamageCallbackObject* getObject()
    {
        if (nTaggedObject & 1)
            return reinterpret_cast<DamageCallbackObject*>(nTaggedObject & ~1ull);
        return reinterpret_cast<DamageCallbackObject*>(this);
    }

    __forceinline ~DamageCallbackStorage()
    {
        if (DamageCallbackObject* pObject = getObject())
        {
            pObject->~DamageCallbackObject();
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};

struct StatList;
struct StatRecord;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x08[0x80];
    StatList* stats;                    // 0x088
    char unk0x90[0x12D];
    unsigned char tableIndex;                 // 0x1BD
};

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};

struct D2DataTablesStrc
{
    char unk0x00[0x1500];
    unsigned int (*pExperience)[9];                  // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char tableIndex)
{
    D2_ASSERT(tableIndex >= 1 && tableIndex <= 3);
    return g_aDataTables[tableIndex].pDataTables;
}

StatRecord* sub_00000001400F94C0(unsigned char tableIndex, int nStat);   // 0x00000001400F94C0
int BaseStat(StatList* stats, int nKey, StatRecord* pRecord);   // 0x0000000140250EA0
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x0000000140254410
int sub_0000000140241200(unsigned char tableIndex, unsigned int nColumn, unsigned int nValue);   // 0x0000000140241200
void sub_00000001403ABA70(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403ABA70
void Trigger(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pDamage, DamageCallbackStorage* pCallback);   // 0x00000001403C9D70

inline int STATLIST_GetUnitBaseStat(D2UnitStrc* pUnit, int nStat)
{
    StatRecord* pRecord = sub_00000001400F94C0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return BaseStat(pUnit->stats, nStat << 16, pRecord);
}

inline int DATATBLS_GetMaxLevel(unsigned char tableIndex, unsigned int nClassId)
{
    if (nClassId > 7)
        nClassId = 0;
    return DATATBLS_GetDataTables(tableIndex)->pExperience[0][nClassId];
}

inline const unsigned int& DATATBLS_GetLevelThreshold(unsigned char tableIndex, unsigned int nClassId, int nLevel)
{
    if (nClassId > 7)
        nClassId = 0;
    return DATATBLS_GetDataTables(tableIndex)->pExperience[nLevel][static_cast<int>(nClassId)];
}

template <class T>
inline const T& Min(const T& tFirst, const T& tSecond)
{
    return tFirst > tSecond ? tSecond : tFirst;
}

// Adds experience to a player, up to the class' last level, and handles the new level when it is one.
// 0x000000014039D000
void SUNITDMG_AddExperienceForPlayer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nOldLevel, unsigned int nExperienceGained)
{
    if (!pUnit || pUnit->dwUnitType != 0)
        return;
    const unsigned int nExperience = STATLIST_GetUnitBaseStat(pUnit, 13);
    unsigned int nNewExperience = nExperienceGained + nExperience;
    const int nClassId = pUnit->dwClassId;
    const unsigned int& nMaxExperience = DATATBLS_GetLevelThreshold(pGame->nItemsTxtVersion, nClassId, DATATBLS_GetMaxLevel(pGame->nItemsTxtVersion, nClassId));
    nNewExperience = Min(nNewExperience, nMaxExperience);
    STATLIST_SetUnitStat(pUnit, 29, nNewExperience - nExperience, 0);
    STATLIST_SetUnitStat(pUnit, 13, nNewExperience, 0);
    if (nOldLevel != sub_0000000140241200(pGame->nItemsTxtVersion, nClassId, nNewExperience))
    {
        sub_00000001403ABA70(pGame, pUnit);
        DamageCallbackStorage tCallback;
        Trigger(pGame, 12, pUnit, nullptr, nullptr, &tCallback);
    }
}
