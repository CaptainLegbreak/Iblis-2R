// Spawns missile 36's monster-mod constant (a missile id) from the owner toward a point, runs a two-int callback on
// the new missile, sends it to the clients in a batch, and returns its unit id (-1 when nothing was made); *pValid
// is cleared when the missile id is out of range.
#include "D2Assert.h"
#include <cstring>
#include <new>

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct D2MonUModTxt
{
    char unk0x00[0x1C];
    int nConstant;                          // 0x1C
};
struct D2DataTablesStrc
{
    char unk0x0000[0x1160];
    int nMissilesTxtRecordCount;            // 0x1160
    char unk0x1164[0x1468 - 0x1164];
    D2MonUModTxt* pMonUModTxt;              // 0x1468
    unsigned long long nMonUModTxtRecordCount; // 0x1470
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pTables;              // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141E14C40
struct D2MissileStrc
{
    unsigned dwFlags;                       // 0x00
    D2UnitStrc* pOwner;                     // 0x08
    D2UnitStrc* pOrigin;                    // 0x10
    D2UnitStrc* pTarget;                    // 0x18
    int nMissile;                           // 0x20
    int nX;                                 // 0x24
    int nY;                                 // 0x28
    char pad2C[0x68 - 0x2C];
    int castId;                             // 0x68
    char pad6C[0x98 - 0x6C];
};

D2UnitStrc* sub_0000000140407790(D2GameStrc* pGame, D2MissileStrc* pParams);   // 0x0000000140407790
void sub_00000001403F97C0(D2UnitStrc* pUnit, D2UnitStrc** ppMissile, unsigned char nCount, D2UnitStrc* pTarget, void* pArg, unsigned short nArg);   // 0x00000001403F97C0
union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
extern void* g_0000000141732CD8[];   // 0x0000000141732CD8

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pTables;
}
__forceinline D2MonUModTxt* GetMonUModTxtRecord(D2DataTablesStrc* pTables, int nIndex)
{
    if (nIndex >= static_cast<int>(pTables->nMonUModTxtRecordCount))
        return nullptr;
    if (static_cast<unsigned int>(nIndex) >= pTables->nMonUModTxtRecordCount)
        return nullptr;
    return &pTables->pMonUModTxt[static_cast<unsigned int>(nIndex)];
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
// The slots of the callable's function table that are used here.
struct FunctionTable_1403DEE80
{
    void* (*pfnDestroy)(void* pThis, unsigned int nFlags);
    void (*pfnInvoke)(void* pThis, D2UnitStrc** ppUnit);
};
struct Lambda_1403DEE80
{
    int nArg1;
    int nArg2;
};
// A type-erased callable with room for its object: bit 0 of the first word set means it is on the heap.
struct alignas(16) Function_1403DEE80
{
    Tagged14005F1C0 tTable;                         // 0x000
    void* aStorage[0x81];       // 0x008

    Function_1403DEE80(const Lambda_1403DEE80& tLambda)
    {
        new (aStorage) Lambda_1403DEE80(tLambda);
        tTable.nValue = reinterpret_cast<unsigned long long>(g_0000000141732CD8);
    }
    ~Function_1403DEE80()
    {
        void* pObject = Get();
        if (pObject)
        {
            (*static_cast<const FunctionTable_1403DEE80* const*>(pObject))->pfnDestroy(pObject, 0);
            sub_000000014005F1C0(&tTable);
        }
    }
    void* Get()
    {
        return tTable.bHeap ? reinterpret_cast<void*>(tTable.nValue & ~1ull) : this;
    }
    explicit operator bool()
    {
        const unsigned long long n = tTable.nValue;
        return (n & 1 ? reinterpret_cast<void*>(n & ~1ull) : this) != nullptr;
    }
    void operator()(D2UnitStrc*& pUnit)
    {
        const bool bHeap = tTable.bHeap;
        void* pObject = bHeap ? reinterpret_cast<void*>(tTable.nValue & ~1ull) : this;
        (*static_cast<const FunctionTable_1403DEE80* const*>(pObject))->pfnInvoke(pObject, &pUnit);
    }
};

struct MissileBatch_1403DEE80
{
    D2UnitStrc* pOwner;                     // 0x00
    D2UnitStrc* pTarget;                    // 0x08
    void* pArg;                             // 0x10
    unsigned short nArg;                    // 0x18
    D2UnitStrc* apMissiles[8];              // 0x20
    unsigned int nCount;                    // 0x60

    __forceinline MissileBatch_1403DEE80(D2UnitStrc* pUnit)
        : pOwner(pUnit), pTarget(nullptr), pArg(nullptr), nArg(0), apMissiles{}, nCount(0)
    {
    }

    __forceinline void Flush()
    {
        sub_00000001403F97C0(pOwner, apMissiles, (unsigned char)nCount, pTarget, pArg, nArg);
        nCount = 0;
    }
    __forceinline void Add(D2UnitStrc* pMissile)
    {
        if (nCount == 8)
            Flush();
        apMissiles[nCount++] = pMissile;
    }
    __forceinline ~MissileBatch_1403DEE80()
    {
        Flush();
    }
};

// 0x00000001403DEE80
int sub_00000001403DEE80(D2GameStrc* pGame, int nArg1, D2UnitStrc* pOwner, int nX, int nY, int nArg2, bool* pValid)
{
    *pValid = true;
    D2DataTablesStrc* pTables = GetTables(pGame->nItemsTxtVersion);
    D2MonUModTxt* pRecord = GetMonUModTxtRecord(pTables, 36);
    const int nMissile = pRecord ? pRecord->nConstant : 0;
    if (nMissile <= -1 || nMissile >= pTables->nMissilesTxtRecordCount)
    {
        *pValid = false;
        return -1;
    }

    int nResult = -1;
    D2MissileStrc tParams;
    memset(&tParams, 0, sizeof(tParams));
    tParams.dwFlags = 1;
    tParams.pOwner = pOwner;
    tParams.nMissile = nMissile;
    tParams.nX = nX;
    tParams.nY = nY;
    tParams.castId = -1;
    MissileBatch_1403DEE80 tBatch(pOwner);
    {
    Function_1403DEE80 fnCallback(Lambda_1403DEE80{ nArg1, nArg2 });
    D2UnitStrc* pMissile = sub_0000000140407790(pGame, &tParams);
    if (pMissile)
    {
        if (fnCallback)
            fnCallback(pMissile);
        tBatch.Add(pMissile);
        nResult = pMissile->dwUnitId;
    }
    }
    tBatch.Flush();
    return nResult;
}
