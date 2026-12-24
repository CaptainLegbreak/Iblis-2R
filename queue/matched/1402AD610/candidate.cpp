#include <string.h>

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0(); // 0x000000014075F1C0
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct Allocator
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void Free(void*);
};

inline void FreeMemory(void* pMemory)
{
    sub_000000014075F1C0();
    if (pMemory)
    {
        reinterpret_cast<Allocator*>((char*)&allocator)->Free(pMemory);
    }
}

struct Grid
{
    char prefix[0x18];
    unsigned long long* cells;
    int* rows;

    void Clear()
    {
        if (rows)
        {
            sub_000000014075F1C0();
            if (rows)
            {
                reinterpret_cast<Allocator*>((char*)&allocator)->Free(rows);
            }
        }
        cells = nullptr;
        rows = nullptr;
    }
};

struct D2DrlgVertexStrc;

struct D2DrlgRoomDataStrc
{
    char prefix[0x20];
    D2DrlgRoomDataStrc* pNext;          // 0x20
};

struct D2DrlgOutdoorInfoStrc
{
    unsigned int dwFlags;               // 0x00
    char unk0x04[4];
    Grid pGrid[4];                      // 0x08
    char unk0xA8[0x10];
    D2DrlgVertexStrc* pVertex;          // 0xB8
    D2DrlgVertexStrc* pRoads[6];        // 0xC0
    char pVertices[0x240];              // 0xF0
    int nVertices;                      // 0x330
    D2DrlgRoomDataStrc* pRoomData;      // 0x338
};

struct D2DrlgLevelStrc
{
    char unk0x00[0x18];
    D2DrlgOutdoorInfoStrc* pOutdoors;   // 0x18
};

struct Tail;
void sub_00000001402B9580(Tail*); // 0x00000001402B9580

// 0x00000001402AD610
void DRLGOUTDOORS_FreeOutdoorInfo(D2DrlgLevelStrc* pLevel, int bKeepRoomData)
{
    D2DrlgOutdoorInfoStrc* pOutdoors = pLevel->pOutdoors;

    if (pOutdoors->dwFlags & 0x20)
    {
        pOutdoors->dwFlags ^= 0x20;
    }

    if (pOutdoors->dwFlags & 0x40)
    {
        pOutdoors->dwFlags ^= 0x40;
    }

    pOutdoors->pGrid[0].Clear();
    pOutdoors->pGrid[1].Clear();
    pOutdoors->pGrid[2].Clear();
    pOutdoors->pGrid[3].Clear();

    sub_00000001402B9580((Tail*)&pOutdoors->pVertex);

    for (int i = 0; i < 6; ++i)
    {
        sub_00000001402B9580((Tail*)&pOutdoors->pRoads[i]);
    }

    memset(pOutdoors->pVertices, 0, sizeof(pOutdoors->pVertices));

    pOutdoors->nVertices = 0;

    if (!bKeepRoomData)
    {
        D2DrlgRoomDataStrc* pRoomData = pOutdoors->pRoomData;
        while (pRoomData)
        {
            D2DrlgRoomDataStrc* pFree = pRoomData;
            pRoomData = pRoomData->pNext;
            FreeMemory(pFree);
        }

        sub_000000014075F1C0();
        if (pLevel->pOutdoors)
        {
            reinterpret_cast<Allocator*>((char*)&allocator)->Free(pLevel->pOutdoors);
        }
        pLevel->pOutdoors = nullptr;
    }
}
