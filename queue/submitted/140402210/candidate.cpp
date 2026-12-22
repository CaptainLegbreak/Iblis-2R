extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// 0x0000000140402210  Source/D2Game/Missiles/MissMode.cpp
// D2R-only server missile do function 42 (missiles.txt pSrvDoFunc), used by flamewaveunveiling: the record's
// sub-missile (+0x3A) is laid out by 0x1402D82E0 into a vector of missile-create parameters (16 inline, the
// D2MissileStrc of 0x140522CD0), each is created, and the missile then moves as 0x1403F17D0 does.
// The inline-storage vector follows the verified AiPetEntryVector (0x1405D83E0).
#include "D2Assert.h"

struct D2DynamicPathStrc;
struct D2MissileDataStrc{char unk0x00[0x30];int nValue30;};
struct D2UnitStrc{int dwUnitType,dwClassId,id;char pC[4];D2MissileDataStrc* pMissileData;char p18[0x20];D2DynamicPathStrc* pDynamicPath;char p40[0xa8];int dwOwnerType,dwOwnerGUID;char pF0[0x38];unsigned dwFlagEx;};
struct IAllocator_415AEB00;

struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};

struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};

IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140BB4BD0

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nItemsTxtVersion;                          // +0x106
};

struct D2MissilesTxt
{
    char _unk0x00[0x3A];
    short wSubMissile3A;                             // +0x3A
    short wSubMissile3C;                             // +0x3C
};

struct D2MissileStrc
{
    unsigned int dwFlags;
    D2UnitStrc* pOwner;
    D2UnitStrc* pOrigin;
    D2UnitStrc* pTarget;
    int nMissile;
    int nX;
    int nY;
    int nTargetX;
    int nTargetY;
    int nGfxArg;
    int nVelocity;
    int nSkill;
    int nSkillLevel;
    unsigned char pad0044[0x24];
    int nCastId;
    unsigned char pad006c[0x2c];
};

struct D2MissileParamVector
{
    D2MissileStrc* pData;                            // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned long long nCapacity : 63;               // +0x10
    unsigned long long bInline : 1;                  // the top bit: inline storage
    D2MissileStrc aInline[16];                       // +0x18

    __forceinline D2MissileParamVector()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 16;
        bInline = 1;
    }

    __forceinline ~D2MissileParamVector()
    {
        if (!bInline)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs actual submitted3772D0 definition proves pointer result and typed game; old void declarations are weak.
// Actual SUNIT_GetOwner Codex00552FD0 has nullable return and no owner-null assert (unlike old converted draft).
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->dwFlagEx&0x400))return nullptr;return sub_00000001403772D0(g,u->dwOwnerType,u->dwOwnerGUID);}
inline int UNITS_GetUnitClassId(D2UnitStrc*u,const char*,int){D2_ASSERT(u);return u->dwClassId;}
const D2MissilesTxt* DATATBLS_GetMissilesTxtRecord(unsigned char nItemsTxtVersion, int nId);   // 0x00000001400DD730
// iblis: differs typed missile record prefix exposes actual sub-missile field3A within the verified1CC-byte record; physical pointer result is unchanged.
struct D2DynamicPathStrc;
inline D2DynamicPathStrc* UnitPath(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->dwUnitType!=5);return u->pDynamicPath;}
// Count layout independently proven by matched0DD730; public count helper returns int.
struct D2DataTablesStrc{char pad[0x1158];void* records;unsigned long long count;};
struct D2DataTablesSlotStrc{D2DataTablesStrc* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
inline int MissileCount(unsigned char v){D2_ASSERT(v>=1&&v<=3);return static_cast<int>(g_aDataTables[v].pDataTables->count);}
bool sub_00000001402D82E0(unsigned char nItemsTxtVersion, D2UnitStrc* pMissile, D2UnitStrc* pOwner, int nMissile, int nSubMissile, D2MissileParamVector* pParams);   // 0x00000001402D82E0
D2UnitStrc* Create(D2GameStrc*, D2MissileStrc*); // 0x0000000140407790

struct Rec1402D78D0
{
    int nType;
    int nUnk4;
    long long nUnk8;
    char* pData;
};

// For a record of type 3, returns the int at +0x30 of the object it points to at +0x10, or 0.
// non-original: defined here because the link knew which registers it leaves alone.
// 0x00000001402D78D0
static __declspec(noinline) int sub_00000001402D78D0(const Rec1402D78D0* pRec)
{
    if (pRec && pRec->nType == 3 && pRec->pData)
    {
        int* pValue = (int*)(pRec->pData + 0x30);
        if (pValue)
            return *pValue;
    }
    return 0;
}

int sub_00000001403F17D0(D2GameStrc* pGame, D2UnitStrc* pMissile);   // 0x00000001403F17D0
// iblis: differs full93847 missile movement source463100 and this real return-value use establish two gameplay parameters and int result; legacy void declaration is weak.

// 0x0000000140402210
int sub_0000000140402210(D2GameStrc* pGame, D2UnitStrc* pMissile)
{
    D2UnitStrc* pOwner = SUNIT_GetOwner(pGame, pMissile);
    if (!pOwner)
    {
        return 2;
    }

    const D2MissilesTxt* pMissilesTxtRecord = DATATBLS_GetMissilesTxtRecord(pGame->nItemsTxtVersion, UNITS_GetUnitClassId(pMissile, __FILE__, __LINE__));
    if (!pMissilesTxtRecord || pMissilesTxtRecord->wSubMissile3A < 0)
    {
        return 2;
    }

    D2DynamicPathStrc* pPath = UnitPath(pMissile);
    // Retail keeps the following nullable-path return; no path-null halt site.
    if (!pPath)
    {
        return 2;
    }

    const int nMissile = pMissilesTxtRecord->wSubMissile3A;
    int nLastMissile = nMissile;
    if (pMissilesTxtRecord->wSubMissile3C >= 0 && pMissilesTxtRecord->wSubMissile3C < MissileCount(pGame->nItemsTxtVersion))
        nLastMissile = pMissilesTxtRecord->wSubMissile3C;


    D2MissileParamVector tParams;
    if (sub_00000001402D82E0(pGame->nItemsTxtVersion, pMissile, pOwner, nMissile, nLastMissile, &tParams))
    {
        D2MissileStrc* const pEnd = tParams.pData + tParams.nSize;
        for (D2MissileStrc* pParam = tParams.pData; pParam != pEnd; ++pParam)
        {
            if (D2UnitStrc* pCreated = Create(pGame, pParam))
            {
                const int nValue = sub_00000001402D78D0(reinterpret_cast<const Rec1402D78D0*>(pMissile));
                if (nValue) { _ReadWriteBarrier(); }
                if (pCreated->dwUnitType == 3 && pCreated->pMissileData)
                {
                    int* const pValue = &pCreated->pMissileData->nValue30;
                    if (pValue)
                    {
                        *pValue = nValue;
                    }
                }
            }
        }
    }

    return sub_00000001403F17D0(pGame, pMissile);
}
