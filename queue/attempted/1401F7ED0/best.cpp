#include "D2Assert.h"
// Takes an active room out of its act: unlinks it from the act's room list, removes it from each neighbour's list of
// near rooms (the last entry fills the gap), resets its drlg room's link and flag (refreshing that room when it is
// marked), then frees the active room.

struct Object
{
    char pad00[0x50];
    unsigned int dwFlags;                   // 0x50
    char pad54[0x04];
    void* pActiveRoom;                      // 0x58
    char pad60[0x40];
    int bFlag;                              // 0xA0
};

struct Room
{
    Room** ppRoomsNear;                     // 0x00
    char pad08[0x10];
    Object* pDrlgRoom;                      // 0x18
    char pad20[0x20];
    int nNumRoomsNear;                      // 0x40
    char pad44[0x10];
    unsigned int dwFlags;                   // 0x54
    char pad58[0x58];
    Room* pRoomNext;                        // 0xB0
};

struct Act_1401F7ED0
{
    char pad00[0x18];
    Room* pRoom;                            // 0x18
    char pad20[0x60];
    int nState;                             // 0x80
};

void sub_00000001402B3B50(Object* object, int deferred);   // 0x00000001402B3B50
void sub_00000001401F7DE0(Room* room);                     // 0x00000001401F7DE0

// 0x00000001401F7ED0
void sub_00000001401F7ED0(Act_1401F7ED0* pAct, Room* pRoom)
{
    D2_ASSERT(pRoom);

    Room* pCurrent = pAct->pRoom;
    Room* pPrevious = nullptr;
    while (true)
    {
        D2_ASSERT(pCurrent);
        if (pCurrent == pRoom)
            break;
        pPrevious = pCurrent;
        pCurrent = pCurrent->pRoomNext;
    }

    if (pPrevious)
        pPrevious->pRoomNext = pRoom->pRoomNext;
    else
        pAct->pRoom = pRoom->pRoomNext;

    for (int i = 0; i < pRoom->nNumRoomsNear; ++i)
    {
        Room* pNear = pRoom->ppRoomsNear[i];
        if (pNear != pRoom)
        {
            for (int j = 0; j < pNear->nNumRoomsNear; ++j)
            {
                if (pNear->ppRoomsNear[j] == pRoom)
                {
                    pNear->ppRoomsNear[j] = pNear->ppRoomsNear[(unsigned int)(pNear->nNumRoomsNear - 1)];
                    --pNear->nNumRoomsNear;
                    break;
                }
            }
        }
    }

    Object* pDrlgRoom = pRoom->pDrlgRoom;
    int bFlag = pRoom->dwFlags & 1;
    int nState = pAct->nState;
    pDrlgRoom->pActiveRoom = nullptr;
    pDrlgRoom->bFlag = bFlag;
    if (pDrlgRoom->dwFlags & 0x100000)
        sub_00000001402B3B50(pDrlgRoom, nState == 0);

    sub_00000001401F7DE0(pRoom);
}
