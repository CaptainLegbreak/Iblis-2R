#include "D2Assert.h"

struct Level_14027FBA0
{
    char unk0x000[0x110];
    unsigned char nFlags110;                // 0x110
    char unk0x111[0x844 - 0x111];
    unsigned char nDrawFlags;                 // 0x844
};

struct D2DrlgLevelStrc
{
    char unk0x000[0x1C8];
    Level_14027FBA0* pLevel1C8;             // 0x1C8
};

struct D2DrlgRoomStrc
{
    char unk0x00[0x2A];
    unsigned short nTiles;                  // 0x2A
    char unk0x2C[0x38 - 0x2C];
    D2DrlgRoomStrc* pPrev;                  // 0x38
    char unk0x40[0x50 - 0x40];
    unsigned int dwFlags;                   // 0x50
    char unk0x54[0x58 - 0x54];
    void* p58;                              // 0x58
    char unk0x60[0x70 - 0x60];
    unsigned char nType;                    // 0x70
    char unk0x71[0x74 - 0x71];
    int nRoomType;                        // 0x74
    char unk0x78[0x90 - 0x78];
    D2DrlgLevelStrc* pLevel;                // 0x90
    char unk0x98[0x1B0 - 0x98];
    D2DrlgRoomStrc* pNext;                  // 0x1B0
};

namespace
{
// 0x000000014027FAF0
__declspec(noinline) void sub_000000014027FAF0_impl(void* pValue, unsigned char nType)
// iblis: differs the type is read as a byte (movzx dl), where the declarations pass an int
{
    D2DrlgRoomStrc* pRoom = (D2DrlgRoomStrc*)pValue;
    if (pRoom->nType == nType)
        return;

    if (pRoom->pNext && pRoom->pPrev)
    {
        pRoom->pNext->pPrev = pRoom->pPrev;
        pRoom->pPrev->pNext = pRoom->pNext;
        pRoom->pNext = 0;
        pRoom->pPrev = 0;
    }

    if (nType < 4)
    {
        D2DrlgRoomStrc* pHead = (D2DrlgRoomStrc*)((char*)pRoom->pLevel->pLevel1C8 + ((unsigned long long)nType * 0x1C0 + 0x130));
        pRoom->pPrev = pHead;
        pRoom->pNext = pHead->pNext;
        pHead->pNext->pPrev = pRoom;
        pHead->pNext = pRoom;
        pRoom->nType = nType;
    }
}
}

inline void sub_000000014027FAF0(void* pValue, unsigned char nFlags) { sub_000000014027FAF0_impl(pValue, nFlags); }
struct Room;
void DRLGACTIVATE_CreateRoom(unsigned char nAct, Room* pRoom);   // 0x000000014027FA30

// Moves a loaded room to type 2 (and on to type 1), loading its tiles first when needed.
// 0x000000014027FC30
void sub_000000014027FC30(unsigned char nAct, D2DrlgRoomStrc* pRoom)
{
    unsigned int dwFlags = pRoom->dwFlags;
    if (!(dwFlags & 0x1000000))
        return;
    if (pRoom->nRoomType == 2 && !(dwFlags & 0x2000000))
        return;
    if (pRoom->nType <= 2)
        return;
    sub_000000014027FAF0(pRoom, 2);
    if (!pRoom->nTiles)
        return;
    if (!pRoom->p58 && !(pRoom->dwFlags & 0x100000))
    {
        Level_14027FBA0* pLevel = pRoom->pLevel->pLevel1C8;
        DRLGACTIVATE_CreateRoom(nAct, (Room*)pRoom);
        D2_ASSERT(pLevel);
        pLevel->nDrawFlags = (pLevel->nFlags110 & 1) ? 5 : 7;
    }
    if (pRoom->nType > 1)
        sub_000000014027FAF0(pRoom, 1);
}
