#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2PalShiftDataStrc
{
    int nId;                                // 0x000
    uint8_t aShift[8][256];                 // 0x004
    uint8_t aBloodShift[8][256];            // 0x804, the same with the blood colours remapped
    D2PalShiftDataStrc* pNext;              // 0x1008
};

struct D2PalShiftEntryStrc
{
    bool bLoading;                          // 0x00
    int nId;                                // 0x04
    D2PalShiftDataStrc* pData;              // 0x08
};

struct PalShiftRequest_1400C6EA0
{
    char unk0x00[0x08];
    uint8_t nVersion;                       // 0x08
    int nId;                                // 0x0C
};

struct LoadedFile_1400C6EA0
{
    void* pUnk0x00;                         // 0x00
    const void* pBytes;                     // 0x08
};

struct MonsterStats;
MonsterStats* sub_000000014006CB50(uint8_t nVersion, int nIndex);   // 0x000000014006CB50

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPoolArg);   // 0x0000000140BC8000
extern _RTL_SRWLOCK g_0000000141E11CC0;   // 0x0000000141E11CC0
struct PalShiftPool_1400C6EA0
{
    char aPool[0x98];                       // 0x00
    _RTL_SRWLOCK tLock;                     // 0x98
};
extern PalShiftPool_1400C6EA0 g_0000000141E11CD0;   // 0x0000000141E11CD0
static D2PalShiftEntryStrc* gpPalShiftEntries;   // 0x0000000141ED2288
static D2PalShiftDataStrc* gpPalShiftList;   // 0x0000000141ED2280
static uint8_t* gpBloodRemap;   // 0x0000000141ED2278

struct Guard_1400C6EA0
{
    _RTL_SRWLOCK* pLock;
    __forceinline explicit Guard_1400C6EA0(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Guard_1400C6EA0() { ReleaseSRWLockExclusive(pLock); }
};

static __forceinline D2PalShiftDataStrc* AllocPalShift()
{
    Guard_1400C6EA0 tGuard(&g_0000000141E11CD0.tLock);
    return (D2PalShiftDataStrc*)sub_0000000140BC8000((sub_0000000140BC7BB0_Object*)&g_0000000141E11CD0);
}

// Called when a monster's palette shift file has been read: keeps the eight tables, and a second set with the blood
// colours remapped for monsters whose record asks for it.
// 0x00000001400C6EA0
void sub_00000001400C6EA0(PalShiftRequest_1400C6EA0* pRequest, LoadedFile_1400C6EA0** ppFile, const int* pStatus)
{
    const int nStatus = *pStatus;
    Guard_1400C6EA0 tGuard(&g_0000000141E11CC0);
    if (nStatus == 3)
    {
        D2PalShiftDataStrc* pData = AllocPalShift();
        memset(pData, 0, sizeof(D2PalShiftDataStrc));
        uint8_t* pShift[1];
        pShift[0] = pData->aShift[0];
        memcpy(pShift[0], (*ppFile)->pBytes, sizeof(pData->aShift));
        const MonsterStats* pStats = sub_000000014006CB50(pRequest->nVersion, pRequest->nId);
        if (pStats && ((const uint8_t*)pStats)[0x11C] == 2)
        {
            memcpy(pData->aBloodShift, pShift[0], sizeof(pData->aBloodShift));
            for (int i = 0; i < 8; ++i)
            {
                for (int j = 0; j < 256; ++j)
                {
            const uint8_t nColor = gpBloodRemap[pShift[0][j]];
            if (nColor)
                pShift[0][j + 0x800] = nColor;
                }
                pShift[0] += 256;
            }
        }
        pData->nId = pRequest->nId;
        pData->pNext = gpPalShiftList;
        gpPalShiftList = pData;
        gpPalShiftEntries[pRequest->nId].pData = pData;
    }
    gpPalShiftEntries[pRequest->nId].bLoading = false;
}
