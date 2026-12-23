// iblis: std:c++17
#include "D2Assert.h"
#include <atomic>

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char _unk0x00[0x2D0];
    int nCount0x2D0;                        // +0x2D0
    char _unk0x2D4[0x1488 - 0x2D4];
    int nLevelsTxtRecordCount;              // +0x1488
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

struct Info_140300510
{
    char _unk0x00[0x1C];
    int nFlags;                             // +0x1C
    char _unk0x20[0xB44 - 0x20];
    unsigned int dwFlags;                   // +0xB44
};

struct D2UnitStrc
{
    int dwUnitType;                         // +0x00
    char _unk0x04[0x88 - 0x04];
    Info_140300510* pInfo;                  // +0x88
    char _unk0x90[0x128 - 0x90];
    unsigned int dwFlags;                   // +0x128
    char _unk0x12C[0x1BD - 0x12C];
    uint8_t nVersion;                       // +0x1BD
};

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int nLevelId;                           // +0x1F8
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x90];
    D2DrlgLevelStrc* pLevel;                // +0x90
};

struct D2ActiveRoomStrc
{
    char _unk0x00[0x18];
    D2DrlgRoomStrc* pDrlgRoom;              // +0x18
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0

struct Filter_140300510
{
    virtual void Slot0();
    virtual bool Test(D2UnitStrc* pUnit);
};

struct Control_140300510
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void Delete();
    std::atomic<long> nStrong;
    std::atomic<long> nWeak;
};

extern Filter_140300510* g_0000000141E15418;   // 0x0000000141E15418
extern Control_140300510* g_0000000141E15420;   // 0x0000000141E15420
extern Filter_140300510* g_0000000141E15428;   // 0x0000000141E15428
extern Control_140300510* g_0000000141E15430;   // 0x0000000141E15430

struct Ref_140300510
{
    Filter_140300510* pData;
    Control_140300510* pControl;

    ~Ref_140300510()
    {
        if (pControl && pControl->nStrong.fetch_sub(1) == 1)
        {
            pControl->Destroy();
            if (pControl->nWeak.fetch_sub(1) - 1 == 0)
            {
                pControl->Delete();
            }
        }
    }
};

inline Ref_140300510 Lock_140300510(Filter_140300510* pData, Control_140300510* pControl)   // weak_ptr::lock
{
    if (pControl)
    {
        long nCount = pControl->nStrong.load();
        while (nCount)
        {
            if (pControl->nStrong.compare_exchange_strong(nCount, nCount + 1))
            {
                return Ref_140300510{ pData, pControl };
            }
        }
        return Ref_140300510{ nullptr, pControl };
    }
    return Ref_140300510{ pData, pControl };
}

// 0x0000000140300510
bool sub_0000000140300510(uint8_t nVersion, D2UnitStrc* pUnit, D2UnitStrc* pOwner)
{
    if (!pUnit)
    {
        return false;
    }

    if (pUnit->dwUnitType == 3 || pUnit->dwUnitType == 4)
    {
        pUnit = pOwner;
        if (!pUnit)
        {
            return false;
        }
    }

    if (pUnit->dwUnitType == 1)
    {
        unsigned int nFlag = 0;
        if (DATATBLS_GetDataTables(pUnit->nVersion)->nCount0x2D0 > 189)
        {
            Info_140300510* pInfo = pUnit->pInfo;
            if (pInfo && pInfo->nFlags < 0)
            {
                nFlag = pInfo->dwFlags & 0x20000000;
            }
        }
        return nFlag != 0;
    }

    if (pUnit->dwUnitType != 0)
    {
        return false;
    }

    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pUnit);
    if (!pRoom)
    {
        return false;
    }

    const int nLevelId = pRoom->pDrlgRoom->pLevel->nLevelId;
    if (nLevelId <= 0 || nLevelId >= DATATBLS_GetDataTables(nVersion)->nLevelsTxtRecordCount)
    {
        return false;
    }

    Ref_140300510 tRef = (pUnit->dwFlags & 0x4000000) ? Lock_140300510(g_0000000141E15428, g_0000000141E15430) : Lock_140300510(g_0000000141E15418, g_0000000141E15420);

    if (!tRef.pData)
    {
        return false;
    }

    return tRef.pData->Test(pUnit);
}
