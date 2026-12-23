// From Iblis-Codex's DRLGPRESET_SpawnHardcodedPresetUnits (1.14d 0x00667890, Source/D2Common/DRLG/Preset.cpp).
#include "D2Assert.h"

typedef unsigned char uint8_t;

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2LvlPrestTxt
{
    char _unk0x00[0x40];
    char szFile[6][60];                     // +0x40
};

struct File;

struct D2PresetUnitStrc
{
    int nMode;                              // +0x00
    int nIndex;                             // +0x04
    int nXpos;                              // +0x08
    D2PresetUnitStrc* pNext;                // +0x10
    void* pMapAI;                           // +0x18
    int nUnitType;                          // +0x20
    int nYpos;                              // +0x24
    unsigned int bSpawned : 1;              // +0x28
    unsigned int nUnused28 : 31;
    int n2C;                                // +0x2C
};

struct D2DrlgMapStrc
{
    int nLevelPrest;                        // +0x00
    int nPickedFile;                        // +0x04
    D2LvlPrestTxt* pLvlPrestTxtRecord;      // +0x08
    File* ptFile;                           // +0x10
    D2DrlgCoordStrc tCoords;                // +0x18
    char _unk0x28[0x58 - 0x28];
    D2PresetUnitStrc* pPresetUnit;          // +0x58
    int bInited;                            // +0x60
};

struct D2DrlgPresetRoomStrc
{
    char _unk0x00[0x08];
    D2DrlgMapStrc* pMap;                    // +0x08
};

struct D2DrlgLevelStrc
{
    char _unk0x00[0x1F8];
    int eLevelId;                           // +0x1F8
};

struct D2SeedStrc
{
    unsigned long long lSeed;
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x30];
    D2SeedStrc pSeed;                       // +0x30
    char _unk0x38[0x40 - 0x38];
    D2DrlgPresetRoomStrc* pMaze;            // +0x40
    char _unk0x48[0x50 - 0x48];
    unsigned int dwFlags;                   // +0x50
    char _unk0x54[0x90 - 0x54];
    D2DrlgLevelStrc* ptDrlgLevel;           // +0x90
};

struct D2DataTablesStrc
{
    char _unk0x00[0xF98];
    int nMonStatsTxtRecordCount;            // +0xF98
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct sub_0000000140BC7BB0_Object;

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
extern sub_0000000140BC7BB0_Object g_0000000141E15610;   // 0x0000000141E15610
extern _RTL_SRWLOCK g_0000000141E156A8;   // 0x0000000141E156A8

void sub_00000001402E8900(uint8_t nVersion, File** ppFile, const char* szPath);   // 0x00000001402E8900
void sub_00000001402E9000(uint8_t nVersion, D2DrlgMapStrc* pDrlgMap, D2SeedStrc* pSeed);   // 0x00000001402E9000
void DRLGPRESET_SpawnMapRivers(void* pMemPool, D2DrlgMapStrc* pDrlgMap);   // 0x00000001402E9510

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Source/D2Common/DRLG/DrlgRoom.cpp, inlined by LTCG
inline D2PresetUnitStrc* DRLGROOM_AllocPresetUnit(D2DrlgRoomStrc* pDrlgRoom, int nUnitType, int nIndex, int nMode, int nX, int nY)
{
    AcquireSRWLockExclusive(&g_0000000141E156A8);
    D2PresetUnitStrc* pPresetUnit = (D2PresetUnitStrc*)sub_0000000140BC8000(&g_0000000141E15610);
    ReleaseSRWLockExclusive(&g_0000000141E156A8);
    *pPresetUnit = {};
    pPresetUnit->nUnitType = nUnitType;
    pPresetUnit->nIndex = nIndex;
    pPresetUnit->nMode = nMode;
    pPresetUnit->nXpos = nX;
    pPresetUnit->nYpos = nY;
    pPresetUnit->pNext = nullptr;
    return pPresetUnit;
}

inline void DRLGPRESET_AddNaviPresetUnit(uint8_t nVersion, D2DrlgMapStrc* pDrlgMap)
{
    int nX = pDrlgMap->tCoords.nPosX + pDrlgMap->tCoords.nWidth / 2;
    int nY = pDrlgMap->tCoords.nPosY + pDrlgMap->tCoords.nHeight / 2;
    nX *= 5;
    nY *= 5;

    const int nMonStatsTxtRecordCount = DATATBLS_GetDataTables(nVersion)->nMonStatsTxtRecordCount;
    D2PresetUnitStrc* pPresetUnit = DRLGROOM_AllocPresetUnit(nullptr, 1, nMonStatsTxtRecordCount <= 266 ? -1 : 266, 1, nX, nY);
    pPresetUnit->pNext = pDrlgMap->pPresetUnit;
    pDrlgMap->pPresetUnit = pPresetUnit;
}

// 0x00000001402E9700
void DRLGPRESET_SpawnHardcodedPresetUnits(uint8_t nVersion, D2DrlgRoomStrc* pDrlgRoom)
{
    D2DrlgMapStrc* pDrlgMap = pDrlgRoom->pMaze->pMap;
    if (!pDrlgMap->ptFile)
    {
        sub_00000001402E8900(nVersion, &pDrlgMap->ptFile, pDrlgMap->pLvlPrestTxtRecord->szFile[pDrlgMap->nPickedFile]);
        sub_00000001402E9000(nVersion, pDrlgMap, &pDrlgRoom->pSeed);
    }

    if (pDrlgMap->bInited == 1)
    {
        pDrlgMap->bInited = 0;

        switch (pDrlgMap->nLevelPrest)
        {
        case 4:
        case 5:
        case 6:
        case 7:
            if (pDrlgRoom->ptDrlgLevel->eLevelId == 2 && pDrlgMap->nPickedFile == 3)
            {
                DRLGPRESET_AddNaviPresetUnit(nVersion, pDrlgMap);
            }
            break;

        case 1:
        case 3:
        case 26:
        case 27:
        case 28:
        case 300:
            if (pDrlgRoom->dwFlags & 0x40000)
            {
                DRLGPRESET_SpawnMapRivers(nullptr, pDrlgMap);
            }
            break;

        default:
            break;
        }
    }

    pDrlgRoom->dwFlags |= 0x2000000;
}
