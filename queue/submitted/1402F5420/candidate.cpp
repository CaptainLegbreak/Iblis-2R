#include <string.h>

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100(); // 0x00000001407D0100
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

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
    sub_00000001407D0100();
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
            sub_00000001407D0100();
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
void sub_0000000140302170(Tail*); // 0x0000000140302170

// 0x00000001402F5420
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

    sub_0000000140302170((Tail*)&pOutdoors->pVertex);

    for (int i = 0; i < 6; ++i)
    {
        sub_0000000140302170((Tail*)&pOutdoors->pRoads[i]);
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

        sub_00000001407D0100();
        if (pLevel->pOutdoors)
        {
            reinterpret_cast<Allocator*>((char*)&allocator)->Free(pLevel->pOutdoors);
        }
        pLevel->pOutdoors = nullptr;
    }
}
