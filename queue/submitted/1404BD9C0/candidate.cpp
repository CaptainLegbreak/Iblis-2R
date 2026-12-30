// iblis: std:c++17
#include "D2Assert.h"

struct Unit
{
    char unk0x000[0x1BD];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
inline Unit* GetPlayer() { return sub_000000014006B290(g_PlayerIndex); }
inline unsigned char GetVersion(const Unit* pUnit) { if (!pUnit) return 0; return pUnit->nItemsTxtVersion; }
inline unsigned char GetGameVersion() { return GetPlayer() ? GetVersion(GetPlayer()) : g_0000000141C78ABF; }

struct Owner_140281190;
struct Data_140281190;
struct D2LevelStrc
{
    char unk0x000[0x1C8];
    Owner_140281190* pDrlg;                 // 0x1C8
    char unk0x1D0[0x1F8 - 0x1D0];
    int nLevelId;                           // 0x1F8
};
struct D2DrlgRoomStrc
{
    char unk0x00[0x90];
    D2LevelStrc* pLevel;                    // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char unk0x08[0x18 - 0x08];
    D2DrlgRoomStrc* data;                   // 0x18
    char unk0x20[0x40 - 0x20];
    unsigned int nNumRooms;                 // 0x40
    char unk0x44[0x80 - 0x44];
    int nSubtileX;                                 // 0x80
    int nSubtileY;                                 // 0x84
};
// The rooms found so far.
struct Rooms
{
    D2ActiveRoomStrc** pData;               // 0x00
    unsigned long long nSize;               // 0x08

    D2ActiveRoomStrc** begin() { return pData; }
    D2ActiveRoomStrc** end() { return pData + nSize; }
    D2ActiveRoomStrc*& operator[](unsigned long long n) { return pData[n]; }
};
Data_140281190* sub_0000000140281190(unsigned char nVersion, Owner_140281190* pDrlg, int nLevelId);   // 0x0000000140281190
// iblis: differs its first argument is the version of the tables, a byte; that unit only hands it on
// What the check of a room looks at: the levels one can see from this one, the rooms, and this level.
struct Context_1404BDBF0
{
    int (*pModes)[8];                       // 0x00
    Rooms* pList;                           // 0x08
    const int* pMode;                       // 0x10
};
int sub_00000001404BDBF0(D2ActiveRoomStrc* pRoom, const Context_1404BDBF0* pContext);   // 0x00000001404BDBF0
// iblis: differs the room under the name this unit uses

// The place of a parameter that the link knew was not used and gave to a local.
struct Place
{
    int nLevelId;
    int nUnused;
};
// Puts what the test accepts first and gives the end of it.
template <class T, class F> __forceinline T* Partition(T* pFirst, T* pLast, F fTest)
{
    while (true)
    {
        while (pFirst != pLast && fTest(*pFirst))
            ++pFirst;
        if (pFirst == pLast)
            break;
        for (--pLast; pFirst != pLast && !fTest(*pLast); --pLast) {}
        if (pFirst == pLast)
            break;
        T t = *pFirst;
        *pFirst = *pLast;
        ++pFirst;
        *pLast = t;
    }
    return pFirst;
}
inline int DUNGEON_GetLevelId(D2ActiveRoomStrc* pRoom) { return pRoom->data->pLevel->nLevelId; }
inline void DUNGEON_ForEachNearRoom(D2ActiveRoomStrc* pRoom, const Context_1404BDBF0* pContext)
{
    D2_ASSERT(pRoom);
    for (unsigned int i = 0; i < pRoom->nNumRooms; ++i)
    {
        if (!sub_00000001404BDBF0(pRoom->ppRoomList[i], pContext))
            break;
    }
}

// Adds the rooms around those of the list, then puts the room itself first in it, before the ones in its row and column.
// 0x00000001404BD9C0
void sub_00000001404BD9C0(Place tPlace, D2ActiveRoomStrc* pRoom, Rooms* pRooms)
{
    const unsigned long long nVersion = GetGameVersion();
    tPlace.nLevelId = DUNGEON_GetLevelId(pRoom);
    int (*pVis)[8] = (int (*)[8])sub_0000000140281190(nVersion, pRoom->data->pLevel->pDrlg, pRoom->data->pLevel->nLevelId);
    Context_1404BDBF0 tContext = { pVis, pRooms, &tPlace.nLevelId };
    const unsigned long long nRooms = pRooms->nSize;
    for (unsigned long long i = 0; i < nRooms; ++i)
        DUNGEON_ForEachNearRoom((*pRooms)[i], &tContext);
    D2ActiveRoomStrc** pMiddle = Partition(pRooms->begin(), pRooms->end(), [&](D2ActiveRoomStrc* p) { return p->nSubtileX == pRoom->nSubtileX || p->nSubtileY == pRoom->nSubtileY; });
    Partition(pRooms->begin(), pMiddle, [&](D2ActiveRoomStrc* p) { return p->nSubtileX == pRoom->nSubtileX && p->nSubtileY == pRoom->nSubtileY; });
}
