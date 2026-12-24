// Iblis-Codex's DRLGTILESUB_PlaceSubstGroup (1.14d 0x0066FAD0, Source/D2Common/DRLG/TileSub.cpp), D2R form: the roof
// tile array is a vector, the shadow tile goes through the D2R tile loader, and listeners hear about every placement.
#include <stdlib.h>

struct D2DrlgCoordStrc
{
    int nPosX;
    int nPosY;
    int nWidth;
    int nHeight;
};

struct D2DrlgGridStrc
{
    void* pUnk0x00;                         // +0x00
    int nWidth;                             // +0x08
    int nHeight;                            // +0x0C
    int nFlags;                             // +0x10
    unsigned long long* pCellsFlags;        // +0x18
    int* pCellsRowOffsets;                  // +0x20
};

struct D2PresetUnitStrc
{
    int nMode;                              // +0x00
    int nIndex;                             // +0x04
    int nXpos;                              // +0x08
    char _unk0x0C[4];
    D2PresetUnitStrc* pNext;                // +0x10
    char _unk0x18[8];
    int nUnitType;                          // +0x20
    int nYpos;                              // +0x24
};

struct D2DrlgSubstGroupStrc
{
    D2DrlgCoordStrc tBox;                   // +0x00
};

struct LayerInfo_1402FF2F0
{
    char _unk0x00[0x1C];
    int bWallLayer;                         // +0x1C
    int bFloorLayer;                        // +0x20
    char _unk0x24[0x98 - 0x24];
    D2PresetUnitStrc* pPresetUnit;          // +0x98
};

struct D2LvlSubTxt
{
    char _unk0x00[0x158];
    LayerInfo_1402FF2F0* pLayerInfo;        // +0x158
    D2DrlgGridStrc tTileTypeGrid[4];        // +0x160
    D2DrlgGridStrc tWallGrid[4];            // +0x200
    D2DrlgGridStrc tFloorGrid;              // +0x2A0
    D2DrlgGridStrc tShadowGrid;             // +0x2C8
};

struct Entry_1402EC080
{
    unsigned long long aData[6];
    Entry_1402EC080* pNext;                 // +0x30
    unsigned long long aData2[2];
};
struct Array_1402EC080
{
    Entry_1402EC080* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
};
void sub_00000001402EC080(Array_1402EC080* pArray, unsigned long long nSize);   // 0x00000001402EC080

struct D2DrlgTileGridStrc
{
    char header[0x10];
    int nWalls;                             // +0x10
    int nFloors;                            // +0x14
    int nShadows;                           // +0x18
    int pad1C;
    Array_1402EC080 tWalls;                 // +0x20
    unsigned long long nWallCount;          // +0x38
    Array_1402EC080 tFloors;                // +0x40
    unsigned long long nFloorCount;         // +0x58
    Array_1402EC080 tRoofs;                 // +0x60
};

struct D2DrlgRoomStrc
{
    char _unk0x00[0x60];
    D2DrlgCoordStrc pDrlgCoord;             // +0x60
    char _unk0x70[0x18];
    D2DrlgTileGridStrc* ptDrlgTiles;        // +0x88
};

struct D2DrlgOutdoorRoomStrc
{
    D2DrlgGridStrc pTileTypeGrid;           // +0x00
};

struct D2UnkOutdoorStrc2
{
    D2DrlgRoomStrc* pDrlgRoom;                  // +0x00
    D2DrlgOutdoorRoomStrc* pOutdoorRooms[4];    // +0x08
    D2DrlgGridStrc* pWallsGrids[4];             // +0x28
    D2DrlgGridStrc* pFloorGrid;                 // +0x48
};

struct Cache;
struct Tile;
Cache* sub_00000001402F9CB0(D2DrlgRoomStrc* pDrlgRoom, int nType, unsigned long long nPacked);   // 0x00000001402F9CB0
Tile* sub_00000001402FA400(unsigned char nVersion, D2DrlgRoomStrc* pDrlgRoom, Tile** ppOutput, int nX, int nY, unsigned long long nPacked, Cache* pCache);   // 0x00000001402FA400
void* sub_00000001402CA5D0(void* pUnused, D2DrlgRoomStrc* pDrlgRoom, int nUnitType, int nUnitId, int nMode, int nX, int nY);   // 0x00000001402CA5D0
void sub_0000000140301530(char* pThis, long long nValue);   // 0x0000000140301530

// Listener list, as in 0x140299D60.
struct Storage_1400781C0
{
    unsigned long long aWords[5];

    Storage_1400781C0(Storage_1400781C0& other);
};
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

inline Storage_1400781C0::Storage_1400781C0(Storage_1400781C0& other)
{
    aWords[0] = 1;
    sub_00000001400781C0(this, &other);
}
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Registry_14028B4C0;
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0

class Handler_1402FEB50
{
public:
    virtual void Destroy(unsigned int nFlags);
    virtual void Invoke(const void* pEvent);
};

struct Listener_1402FEB50
{
    Storage_1400781C0 tHandler;             // 0x00
    unsigned long long n28;                 // 0x28

    Listener_1402FEB50(Listener_1402FEB50& other) : tHandler(other.tHandler), n28(other.n28)
    {
    }

    ~Listener_1402FEB50()
    {
        struct W_pHandler_0 { Handler_1402FEB50* v; }; W_pHandler_0 w_pHandler; w_pHandler.v = (*(const unsigned char*)&tHandler & 1)
            ? (Handler_1402FEB50*)(tHandler.aWords[0] & ~1ULL) : (Handler_1402FEB50*)&tHandler; Handler_1402FEB50*& pHandler = w_pHandler.v;
        if (pHandler)
        {
            pHandler->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)&tHandler);
        }
    }

    Handler_1402FEB50* Get()
    {
        return (*(const unsigned char*)&tHandler & 1)
            ? (Handler_1402FEB50*)(tHandler.aWords[0] & ~1ULL) : (Handler_1402FEB50*)&tHandler;
    }

    void operator()(const void* pEvent)
    {
        if (Get())
            Get()->Invoke(pEvent);
    }
};

struct ListenerList_1402FEB50
{
    Listener_1402FEB50* pData;              // 0x00
    unsigned long long nCount;              // 0x08
};

struct Table_14028B520;
Table_14028B520* sub_000000014028B520();   // 0x000000014028B520
void sub_00000001415B2EF0();   // 0x00000001415B2EF0
struct Initializer_1402FEB50
{
    Initializer_1402FEB50()
    {
        sub_000000014028B520();
        atexit(sub_00000001415B2EF0);
    }
};
extern ListenerList_1402FEB50 g_0000000141F8D278;   // 0x0000000141F8D278
inline ListenerList_1402FEB50* GetWatchers_1402FEB50()
{
    static Initializer_1402FEB50 s_tInit;
    return &g_0000000141F8D278;
}

inline void Notify_1402FEB50(ListenerList_1402FEB50* pList, const void* pEvent)
{
    if (!*(const char*)sub_000000014028B4C0())
        return;
    for (Listener_1402FEB50* pListener = pList->pData; pListener != pList->pData + pList->nCount; ++pListener)
    {
        Listener_1402FEB50 tListener(*pListener);
        tListener(pEvent);
    }
}

struct SubstEvent_1402FEB50
{
    D2LvlSubTxt* pLvlSubTxtRecord;          // 0x00
    D2DrlgRoomStrc* pDrlgRoom;              // 0x08
    D2DrlgSubstGroupStrc* pSubstGroup;      // 0x10
    int nGroup;                             // 0x18
    int nX;                                 // 0x1C
    int nY;                                 // 0x20
};

// Source/D2Common/DRLG/DrlgGrid.cpp, inlined by LTCG
inline unsigned long long DRLGGRID_GetGridEntry(D2DrlgGridStrc* pDrlgGrid, int nX, int nY)
{
    return (pDrlgGrid->pCellsFlags + pDrlgGrid->pCellsRowOffsets[nY])[nX];
}

union TileFlags_1402FEB50
{
    unsigned long long nFlags;
    int nValue;
    struct
    {
        unsigned long long nLow : 27;
        unsigned long long bShadow : 1;
        unsigned long long nHigh : 36;
    };
};

inline TileFlags_1402FEB50* DRLGGRID_GetGridCell(D2DrlgGridStrc* pDrlgGrid, int nX, int nY)
{
    return (TileFlags_1402FEB50*)&(pDrlgGrid->pCellsFlags + pDrlgGrid->pCellsRowOffsets[nY])[nX];
}

inline void DRLGGRID_SetGridEntry(D2DrlgGridStrc* pDrlgGrid, int nX, int nY, long long nValue)
{
    sub_0000000140301530((char*)&(pDrlgGrid->pCellsFlags + pDrlgGrid->pCellsRowOffsets[nY])[nX], nValue);
}

inline unsigned long long DRLGTILESUB_GetFloorGridEntry(D2LvlSubTxt* pLvlSubTxtRecord, int nX, int nY)
{
    if (pLvlSubTxtRecord->pLayerInfo->bFloorLayer)
    {
        return DRLGGRID_GetGridEntry(&pLvlSubTxtRecord->tFloorGrid, nX, nY);
    }
    return 0;
}

inline void DRLGROOMTILE_ReallocRoofTileGrid(D2DrlgTileGridStrc* pTileGrid, int nAdditionalRoofs)
{
    if (nAdditionalRoofs)
    {
        struct W_pRoofs_0 { Array_1402EC080* v; }; W_pRoofs_0 w_pRoofs; w_pRoofs.v = &pTileGrid->tRoofs; Array_1402EC080*& pRoofs = w_pRoofs.v;
        sub_00000001402EC080(pRoofs, pRoofs->nSize + nAdditionalRoofs);
        int nCounter = 0;
        while (nCounter < pTileGrid->nShadows - 1)
        {
            pRoofs->pData[nCounter].pNext = &pRoofs->pData[nCounter + 1];
            ++nCounter;
        }
        pRoofs->pData[pRoofs->nSize - 1].pNext = nullptr;
    }
}

inline void DRLGROOMTILE_InitTileShadow(unsigned char nVersion, D2DrlgRoomStrc* pDrlgRoom, int nX, int nY, unsigned long long nFlags)
{
    sub_00000001402FA400(nVersion, pDrlgRoom, nullptr, nX, nY, nFlags, sub_00000001402F9CB0(pDrlgRoom, 13, nFlags));
}

inline void SKILLS_GameTileToSubtileCoords(int* pX, int* pY)
{
    *pX *= 5;
    *pY *= 5;
}

inline void DRLGTILESUB_AddPresetUnits(int nX, int nY, D2DrlgSubstGroupStrc* pSubstGroup, D2UnkOutdoorStrc2* pOutdoor, D2LvlSubTxt* pLvlSubTxtRecord)
{
    int nSubX = nX;
    int nSubY = nY;
    int nMinX = pSubstGroup->tBox.nPosX;
    int nMinY = pSubstGroup->tBox.nPosY;
    int nSizeX = pSubstGroup->tBox.nWidth;
    int nSizeY = pSubstGroup->tBox.nHeight;

    SKILLS_GameTileToSubtileCoords(&nSubX, &nSubY);
    SKILLS_GameTileToSubtileCoords(&nMinX, &nMinY);
    SKILLS_GameTileToSubtileCoords(&nSizeX, &nSizeY);

    for (D2PresetUnitStrc* pPresetUnit = pLvlSubTxtRecord->pLayerInfo->pPresetUnit; pPresetUnit; pPresetUnit = pPresetUnit->pNext)
    {
        if (pPresetUnit->nXpos > nMinX && pPresetUnit->nYpos > nMinY && pPresetUnit->nXpos < nMinX + nSizeX && pPresetUnit->nYpos < nMinY + nSizeY)
        {
            sub_00000001402CA5D0(nullptr, pOutdoor->pDrlgRoom, pPresetUnit->nUnitType, pPresetUnit->nIndex, pPresetUnit->nMode, nSubX + pPresetUnit->nXpos - nMinX, nSubY + pPresetUnit->nYpos - nMinY);
        }
    }
}

// 0x00000001402FEB50
void sub_00000001402FEB50(unsigned char nVersion, int nX, int nY, D2UnkOutdoorStrc2* pOutdoor, D2DrlgSubstGroupStrc* pSubstGroup, D2LvlSubTxt* pLvlSubTxtRecord, int nOffset, int nGroup)
{
    const int nWallLayers = pLvlSubTxtRecord->pLayerInfo->bWallLayer;
    D2DrlgRoomStrc* pDrlgRoom = pOutdoor->pDrlgRoom;
    D2DrlgTileGridStrc* pTileGrid = pDrlgRoom->ptDrlgTiles;
    const int nBaseY = pSubstGroup->tBox.nPosY;
    struct W_nBaseX_9 { int v; }; W_nBaseX_9 w_nBaseX; w_nBaseX.v = nOffset + pSubstGroup->tBox.nPosX;
    int nCounter = 0;

    for (int j = 0; j < pSubstGroup->tBox.nHeight; ++j)
    {
        for (int i = 0; i < pSubstGroup->tBox.nWidth; ++i)
        {
            if (DRLGGRID_GetGridCell(&pLvlSubTxtRecord->tShadowGrid, i + w_nBaseX.v, nBaseY + j)->bShadow)
            {
                ++nCounter;
            }
        }
    }

    DRLGROOMTILE_ReallocRoofTileGrid(pTileGrid, nCounter);

    for (int j = 0; j < pSubstGroup->tBox.nHeight; ++j)
    {
        for (int i = 0; i < pSubstGroup->tBox.nWidth; ++i)
        {
            unsigned long long nFlags = DRLGTILESUB_GetFloorGridEntry(pLvlSubTxtRecord, i + w_nBaseX.v, nBaseY + j);
            if (nFlags & 2)
            {
                DRLGGRID_SetGridEntry(pOutdoor->pFloorGrid, i + nX, j + nY, nFlags | 0x80);
            }

            for (int nLayer = 0; nLayer < nWallLayers; ++nLayer)
            {
                nFlags = DRLGGRID_GetGridEntry(&pLvlSubTxtRecord->tWallGrid[nLayer], i + w_nBaseX.v, nBaseY + j);
                if (nFlags & 1 && pOutdoor->pWallsGrids[nLayer])
                {
                    DRLGGRID_SetGridEntry(pOutdoor->pWallsGrids[nLayer], i + nX, j + nY, nFlags);
                }


                if ((DRLGGRID_GetGridCell(&pLvlSubTxtRecord->tTileTypeGrid[nLayer], i + w_nBaseX.v, nBaseY + j)->nValue) && pOutdoor->pOutdoorRooms[nLayer])
                {
                    DRLGGRID_SetGridEntry(&pOutdoor->pOutdoorRooms[nLayer]->pTileTypeGrid, i + nX, j + nY, (DRLGGRID_GetGridCell(&pLvlSubTxtRecord->tTileTypeGrid[nLayer], i + w_nBaseX.v, nBaseY + j)->nValue));
                }
            }

            nFlags = DRLGGRID_GetGridEntry(&pLvlSubTxtRecord->tShadowGrid, i + w_nBaseX.v, nBaseY + j);
            if (nFlags & 0x8000000)
            {
                DRLGROOMTILE_InitTileShadow(nVersion, pDrlgRoom, pDrlgRoom->pDrlgCoord.nPosX + nX + i, pDrlgRoom->pDrlgCoord.nPosY + nY + j, nFlags);
            }
        }
    }

    DRLGTILESUB_AddPresetUnits(nX, nY, pSubstGroup, pOutdoor, pLvlSubTxtRecord);

    SubstEvent_1402FEB50 tEvent;
    tEvent.pLvlSubTxtRecord = pLvlSubTxtRecord;
    tEvent.pSubstGroup = pSubstGroup;
    tEvent.pDrlgRoom = pDrlgRoom;
    tEvent.nGroup = nGroup;
    tEvent.nX = nX;
    tEvent.nY = nY;
    Notify_1402FEB50(GetWatchers_1402FEB50(), &tEvent);
}
