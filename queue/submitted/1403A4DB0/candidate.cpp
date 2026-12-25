// iblis: std:c++17
#include "D2Assert.h"
#include <emmintrin.h>

extern "C" float ceilf(float);   // 0x0000000141518C38

struct D2UnitStrc;
struct D2GameStrc
{
    char pad00[0x106];
    unsigned char nVersion;                 // 0x106
    char pad107[0x65];
    unsigned int nSkillUseCounter;                       // 0x16C
    int dwGameFrame;                        // 0x170
    char pad174[0x17974];
    char tCastHits[0x20];                   // 0x17AE8
};
struct D2MissileDataStrc
{
    char pad00[0xC];
    short nSkillId, nSkillLevel;            // 0x0C
    char pad10[4];
    float flCurrentFrame;                   // 0x14
    char pad18[4];
    unsigned int dwHitState;                   // 0x1C
};
struct D2UnitStrc
{
    int dwUnitType, dwClassId;
    unsigned int dwUnitId;
    int nMode;
    D2MissileDataStrc* pMissileData;        // 0x10
    char pad18[0xD0];
    int nOwnerType, nOwnerId;               // 0xE8
    char padF0[0x38];
    unsigned int secondaryFlags;            // 0x128
    int dwOwnerGUID;                        // 0x12C
};
struct Record_1400C5F30
{
    char pad00[0xD0];
    unsigned int dwHitFlags;                // 0xD0
    unsigned short wResultFlags;            // 0xD4
};

struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct DamageCallbackObject
{
    virtual ~DamageCallbackObject();
};
struct Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0*);   // 0x000000014005EF70
struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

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

    __forceinline DamageCallbackStorage(const DamageCallbackStorage& tOther)
    {
        nTaggedObject = 1;
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData + 0x08), _mm_set_epi64x(0, 0));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(aInlineData + 0x18), _mm_set_epi32(0, 0, 0, 0));
        sub_000000014006E5A0(reinterpret_cast<Storage_14006E5A0*>(this), reinterpret_cast<Storage_14006E5A0*>(const_cast<DamageCallbackStorage*>(&tOther)));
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
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct DamageListEntry { int words[3]; };

struct DamageAllocationRef { void* pMemory; };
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
            const DamageAllocationRef tAllocation = { pData };
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, tAllocation.pMemory);
        }
    }
};

struct D2DamageHeadStrc
{
    unsigned int dwHitFlags;
    unsigned short wResultFlags;
    unsigned short wExtra;
    int aFieldsBeforeList[14];
};
struct D2DamageTailStrc
{
    int aFieldsBeforeAmount[7];
    int nAmount;
    int aOtherFields[3];
    int nEffectParam;
    bool bHitClassActiveSet;
    int aLaterFields[3];
};
struct D2DamageStrc : D2DamageHeadStrc
{
    DamageList damageList;
    D2DamageTailStrc tTail;
    DamageCallbackStorage callback;
    __forceinline D2DamageStrc() : D2DamageHeadStrc{}, tTail{} {}
};

static_assert(sizeof(D2DamageStrc) == 0x180, "x64 damage layout");

Record_1400C5F30* sub_00000001400C5F30(unsigned char nVersion, int nId);   // 0x00000001400C5F30
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nType, int nGUID);   // 0x000000014032BC80
int sub_0000000140290A90(void* pMissile, void* pOwner, void* pTarget);   // 0x0000000140290A90
struct Table_140282080;
struct RangeList_140281F10;
int sub_0000000140282080(const Table_140282080* pList, unsigned int nCastId, int nUnitId, int nType, int nFrame);   // 0x0000000140282080
int sub_0000000140281F10(RangeList_140281F10* pList, unsigned int nCastId, int nUnitId, int nType, int nFrame, int nFrames);   // 0x0000000140281F10
void MISSMODE_FillDamageParams(D2GameStrc* pGame, D2UnitStrc* pOwner, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x0000000140397910
void sub_00000001403974C0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, D2DamageStrc* pDamage);   // 0x00000001403974C0
// iblis: differs the damage goes along as a fourth argument, which its body hands on unread
void Trigger(D2GameStrc* pGame, int nEvent, D2UnitStrc* pUnit, D2UnitStrc* pTarget, void* pDamage, DamageCallbackStorage* pCallback);   // 0x000000014037E0C0

inline unsigned int UNITS_GetClassId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwClassId;
}

inline unsigned int UNITS_GetCastId(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

inline void UNITS_SetCastId(D2UnitStrc* pUnit, unsigned int nCastId)
{
    if (pUnit)
        pUnit->dwOwnerGUID = nCastId;
}

inline unsigned int GAME_NewCastId(D2GameStrc* pGame)
{
    if (!pGame)
        return ~0u;
    const unsigned int nCounter = pGame->nSkillUseCounter;
    const unsigned int nCastId = nCounter == 0x7FFFFFFEu ? 1 : nCounter + 1;
    pGame->nSkillUseCounter = nCastId;
    return nCastId;
}

inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (!(pUnit->secondaryFlags & 0x400))
        return nullptr;
    return sub_000000014032BC80(pGame, pUnit->nOwnerType, pUnit->nOwnerId);
}

inline unsigned int MISSILE_GetFlags(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return pData->dwHitState;
}

inline void MISSILE_SetFlags(D2UnitStrc* pUnit, unsigned int dwHitState)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return;
    pData->dwHitState = dwHitState;
}

inline int MISSILE_GetCurrentFrame(D2UnitStrc* pUnit)
{
    if (!pUnit || pUnit->dwUnitType != 3)
        return 0;
    D2MissileDataStrc* pData = pUnit->pMissileData;
    if (!pData)
        return 0;
    return (int)ceilf(pData->flCurrentFrame / 40.0f);
}

inline bool CanHit(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget)
{
    return sub_0000000140282080(reinterpret_cast<const Table_140282080*>(pGame->tCastHits), UNITS_GetCastId(pMissile), pTarget->dwUnitId, pTarget->dwUnitType, pGame->dwGameFrame) != 0;
}

inline void AddHit(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int nFrames)
{
    sub_0000000140281F10(reinterpret_cast<RangeList_140281F10*>(pGame->tCastHits), UNITS_GetCastId(pMissile), pTarget->dwUnitId, pTarget->dwUnitType, pGame->dwGameFrame, nFrames);
}

// 0x00000001403A4DB0
int sub_00000001403A4DB0(D2GameStrc* pGame, D2UnitStrc* pMissile, D2UnitStrc* pTarget, int nArg)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    switch (sub_0000000140290A90(pMissile, pOwner, pTarget))
    {
    case 0:
        UNITS_SetCastId(pMissile, GAME_NewCastId(pGame));
        return 4;
    case 1:
        break;
    default:
        return 1;
    }

    if (pTarget)
    {
        const int nFrame = pGame->dwGameFrame;
        const int nType = pTarget->dwUnitType;
        const int nId = pTarget->dwUnitId;
        if (sub_0000000140282080(reinterpret_cast<const Table_140282080*>(pGame->tCastHits), UNITS_GetCastId(pMissile), nId, nType, nFrame))
        {
            D2DamageStrc tDamage;
            // the second argument is never read and the link removed it, so its value here is not known
            MISSMODE_FillDamageParams(pGame, nullptr, pMissile, pTarget, &tDamage);
            const Record_1400C5F30* pRecord = sub_00000001400C5F30(pGame->nVersion, UNITS_GetClassId(pMissile));
            if (pRecord)
            {
                tDamage.dwHitFlags |= pRecord->dwHitFlags;
                tDamage.wResultFlags |= pRecord->wResultFlags;
            }
            sub_00000001403974C0(pGame, pMissile, pTarget, &tDamage);
            if (!(MISSILE_GetFlags(pMissile) & 4) && (tDamage.wResultFlags & 1))
            {
                {
                    DamageCallbackStorage tCallback(tDamage.callback);
                    Trigger(pGame, 15, pOwner, pTarget, &tDamage, &tCallback);
                }
                MISSILE_SetFlags(pMissile, MISSILE_GetFlags(pMissile) | 4);
            }
            const int nFrames = MISSILE_GetCurrentFrame(pMissile) + 1;
            const int nHitFrame = pGame->dwGameFrame;
            const int nHitType = pTarget->dwUnitType;
            const int nHitId = pTarget->dwUnitId;
            sub_0000000140281F10(reinterpret_cast<RangeList_140281F10*>(pGame->tCastHits), UNITS_GetCastId(pMissile), nHitId, nHitType, nHitFrame, nFrames);
        }
    }
    return 10;
}
