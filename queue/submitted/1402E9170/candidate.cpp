// iblis: tls:exe
#include "D2Assert.h"
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x00000001405DB460
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140B3AB00
    void Slot2() override;   // 0x0000000140B3AB40
    void Slot3() override;   // 0x0000000140B3ABB0
    void Free(void* pMemory) override;   // 0x0000000140B3ABF0
    virtual void Slot5();   // 0x0000000140B3AC30
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler lays the block behind the guard out at the end, where the retail build's profile kept it in place.
// The footer stands in a namespace here, because under both plain names the compiler takes that block for one that hardly
// ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern IAllocator_415AEB00* g_0000000141FA3C08;   // 0x0000000141FA3C08
extern int g_0000000141FA3C10;   // 0x0000000141FA3C10
extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// The body of 0x140B3AC60, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    if (g_0000000141FA3C10 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141FA3C10);
        if (g_0000000141FA3C10 == -1)
        {
            g_0000000141FA3C08 = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
            crt::_Init_thread_footer(&g_0000000141FA3C10);
        }
    }
    return g_0000000141FA3C08;
}

struct D2ClientStrc;
struct StatList;
struct StatRecord;
struct Target_140313930;
struct HeapInit_14075F1C0;
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int classId;                            // 0x004
    int id;                                 // 0x008
    int mode;                               // 0x00C
    char pad010[0x78];
    StatList* stats;                        // 0x088
    char pad090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
struct Level
{
    char pad000[0x1F8];
    int id;                                 // 0x1F8
};
struct RoomData
{
    char pad00[0x90];
    Level* level;                           // 0x90
};
struct D2ActiveRoomStrc
{
    D2ActiveRoomStrc** ppRoomList;          // 0x00
    char pad08[0x10];
    RoomData* data;                         // 0x18
    char pad20[0x20];
    unsigned int nNumRooms;                 // 0x40
};
struct Count
{
    int levelId;                            // 0x00
    int units;                              // 0x04
    // non-original: empty; the original had an object with cleanup in scope, which orders the assert blocks this way
    ~Count() {}
};
struct Message_1402E9170
{
    char pad000[0x208];
    Message_1402E9170* pNext;               // 0x208
};
struct D2GameStrc
{
    char pad0000[0x101];
    unsigned char n101;                     // 0x0101
    unsigned char n102;                     // 0x0102
    char pad0103[0x35];
    D2ClientStrc* pClientList;              // 0x0138
    int nClients;                           // 0x0140
};
struct CharacterPreview_1402E8EA0
{
    char aData[0x100];
};
struct D2ClientStrc
{
    int nClientId;                          // 0x000
    int nState;                             // 0x004
    char pad008[0x164];
    CharacterPreview_1402E8EA0 tPreview;    // 0x16C
    int nUnitType;                          // 0x26C
    int nUnitId;                            // 0x270
    char pad274[4];
    D2UnitStrc* pPlayer;                    // 0x278
    char pad280[0x30];
    D2GameStrc* pGame;                      // 0x2B0
    char pad2B8[8];
    D2ActiveRoomStrc* pRoom;                // 0x2C0
    Message_1402E9170* pFirstMessage;       // 0x2C8
    Message_1402E9170* pLastMessage;        // 0x2D0
    Message_1402E9170* pFreeMessages;       // 0x2D8
    char pad2E0[0x4E0 - 0x2E0];
    unsigned int dwFlags;                   // 0x4E0
    char pad4E4[0x628 - 0x4E4];
    D2ClientStrc* pListNext;                // 0x628
    D2ClientStrc* pNextInTable;             // 0x630
};
extern int g_0000000141DEE978;   // 0x0000000141DEE978
extern D2ClientStrc* g_0000000141DEE980[256];   // 0x0000000141DEE980
#pragma pack(push, 1)
struct PlayerLeftPacket_1402E9170
{
    unsigned char nId;                      // 0x00
    int nUnitId;                            // 0x01
};
#pragma pack(pop)
struct Range_140313930
{
    const void* pBegin;                     // 0x00
    const void* pEnd;                       // 0x08
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nClientId, const Range_140313930* pRange);   // slot 5
};
extern char g_0000000141915830[];   // 0x0000000141915830
D2UnitStrc* sub_000000014032BC80(D2GameStrc* pGame, int nUnitType, int nUnitId);   // 0x000000014032BC80
void sub_00000001402E7B40(unsigned int nClientId);   // 0x00000001402E7B40
void CLIENTS_FillCharacterPreviewInfo(D2ClientStrc* pClient, CharacterPreview_1402E8EA0* pPreview);   // 0x00000001402E8EA0
StatRecord* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int BaseStat(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB00
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0
void PARTY_LeaveParty(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140332860
void PLAYERPETS_FreeList(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140317B90
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
void sub_000000014032D800(D2GameStrc* pGame, void (*pfnCallback)(D2GameStrc*, D2UnitStrc*, void*), void* pArg);   // 0x000000014032D800
void sub_0000000140329C60(D2GameStrc* pGame, D2UnitStrc* unit, Count* count);   // 0x0000000140329C60
struct Owner_140329BB0;
void sub_0000000140329BB0(Owner_140329BB0* self, void* pUnused, unsigned char flag, int value);   // 0x0000000140329BB0
void sub_000000014031B0F0(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014031B0F0
void sub_00000001401F79B0(D2ActiveRoomStrc* pRoom, int nUnitType, int nUnitId);   // 0x00000001401F79B0
void Remove(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032A3A0
void sub_00000001402E8D30(D2ClientStrc* pClient, D2ActiveRoomStrc* pNew, D2ActiveRoomStrc* pOld);   // 0x00000001402E8D30
void sub_00000001401F7CC0(D2ActiveRoomStrc* pRoom, Target_140313930* pTarget);   // 0x00000001401F7CC0
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct Object_1402EA930;
void sub_00000001402EA930(void* pDeleter, Object_1402EA930* pObject);   // 0x00000001402EA930

inline Target_140313930* AsTarget(D2ClientStrc* pClient)
{
    return reinterpret_cast<Target_140313930*>(pClient);
}
inline D2UnitStrc* CLIENTS_GetPlayer(D2ClientStrc* hClient, bool bNoLookUp)
{
    D2ClientStrc* pClient = hClient;
    D2_ASSERT(pClient);
    if (pClient->dwFlags & 1)
        return pClient->pPlayer;
    if (bNoLookUp)
        return pClient->pPlayer;
    if (!pClient->pPlayer)
        return nullptr;
    D2UnitStrc* pPlayer = sub_000000014032BC80(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}
inline D2ClientStrc* GAME_GetClient(D2GameStrc* pGame, int nClientId)
{
    for (D2ClientStrc* pClient = pGame->pClientList; pClient; pClient = pClient->pListNext)
        if (pClient->nClientId == nClientId)
            return pClient;
    return nullptr;
}
inline int UNITS_GetBaseStat(D2UnitStrc* pUnit, int nStat)
{
    StatRecord* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    if (!pUnit->stats)
        return 0;
    return BaseStat(pUnit->stats, nStat << 16, pRecord);
}
inline int CLIENTS_GetBucket(const int& nClientId)
{
    return nClientId & 0xFF;
}
template <class T> inline void SendPacket(D2ClientStrc* pClient, const T& tPacket)
{
    sub_00000001403147B0(AsTarget(pClient));
    Range_140313930 tRange = { &tPacket, &tPacket + 1 };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nClientId, &tRange);
}
inline void SendPlayerLeft(D2ClientStrc* pClient, int nUnitId)
{
    PlayerLeftPacket_1402E9170 tPacket;
    tPacket.nId = 0x5C;
    tPacket.nUnitId = nUnitId;
    SendPacket(pClient, tPacket);
}
inline void GAME_SendPlayerLeft(D2GameStrc* pGame, D2ClientStrc* pClient)
{
    D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pClient, false);
    if (!pPlayer)
        return;
    for (D2ClientStrc* p = pGame->pClientList; p; p = p->pListNext)
        if (p->nState == 4)
            SendPlayerLeft(p, pPlayer->id);
}
// A player who leaves a town empty closes its shops.
__forceinline void VENDORS_PlayerLeft(D2GameStrc* pGame, D2UnitStrc* pPlayer, Count& tCount)
{
    if (pGame->n101 == 3)
        return;
    D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
    if (!pRoom)
        return;
    const int nLevelId = pRoom->data->level->id;
    tCount.units = 0;
    tCount.levelId = nLevelId;
    unsigned char nAct = 0;
    bool bTown = false;
    switch (nLevelId)
    {
    case 1:
        bTown = true;
        nAct = 0;
        break;
    case 40:
        bTown = true;
        nAct = 1;
        break;
    case 75:
        bTown = true;
        nAct = 2;
        break;
    case 103:
        bTown = true;
        nAct = 3;
        break;
    }
    if (bTown)
    {
        sub_000000014032D800(pGame, reinterpret_cast<void (*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_0000000140329C60), &tCount);
        --tCount.units;
        sub_0000000140329BB0(reinterpret_cast<Owner_140329BB0*>(pGame), nullptr, nAct, tCount.units == 0);
    }
}

inline void DUNGEON_GetRooms(D2ActiveRoomStrc* pRoom, D2ActiveRoomStrc*** pppRooms, unsigned int* pnRooms)
{
    *pnRooms = pRoom->nNumRooms;
    *pppRooms = pRoom->ppRoomList;
}
inline void DUNGEON_RemoveClient(D2ActiveRoomStrc* pRoom, D2ClientStrc* pClient)
{
    D2ActiveRoomStrc** ppRooms;
    unsigned int nRooms;
    DUNGEON_GetRooms(pRoom, &ppRooms, &nRooms);
    for (unsigned int i = 0; i < nRooms; ++i)
        sub_00000001401F7CC0(ppRooms[i], AsTarget(pClient));
}
inline Message_1402E9170* CLIENTS_PopMessage(D2ClientStrc* pClient)
{
    Message_1402E9170* pMessage = pClient->pFirstMessage;
    if (pClient->pLastMessage == pMessage)
    {
        pClient->pLastMessage = nullptr;
        pClient->pFirstMessage = nullptr;
    }
    if (pMessage)
        pClient->pFirstMessage = pMessage->pNext;
    return pMessage;
}
// Removes a client from a game: its place in the lists, its player, its rooms and its messages.
// 0x00000001402E9170
void sub_00000001402E9170(D2GameStrc* pGame, int nClientId)
{
    Count tCount;                           // the players left in a town, for VENDORS_PlayerLeft
    D2_ASSERT(pGame);
    sub_00000001402E7B40(nClientId);
    D2ClientStrc* pClient = GAME_GetClient(pGame, nClientId);
    D2_ASSERT(pClient);
    D2_ASSERT(!CLIENTS_GetPlayer(pClient, false) || pClient->nState > 2);

    CLIENTS_FillCharacterPreviewInfo(pClient, &pClient->tPreview);
    // When the last player in the list leaves, the one before it sets the game's level.
    D2UnitStrc* pLeaving = CLIENTS_GetPlayer(pClient, false);
    if (pLeaving)
    {
        D2UnitStrc* pPrevious = nullptr;
        for (D2ClientStrc* p = pGame->pClientList; p; p = p->pListNext)
        {
            if (CLIENTS_GetPlayer(p, false) == pLeaving)
                break;
            D2UnitStrc* pOther = CLIENTS_GetPlayer(p, false);
            if (pOther)
                pPrevious = pOther;
        }
        D2UnitStrc* pLast = pLeaving;
        for (D2ClientStrc* p = pClient; p; p = p->pListNext)
        {
            D2UnitStrc* pOther = CLIENTS_GetPlayer(p, false);
            if (pOther)
                pLast = pOther;
        }
        if (pPrevious && pLast == CLIENTS_GetPlayer(pClient, false))
            pGame->n102 = (unsigned char)UNITS_GetBaseStat(pPrevious, 12);
    }
    int nBucket = CLIENTS_GetBucket(nClientId);
    // The debug build copies the leaving client's name here; nothing of that is left in this build.
    char szName[61];
    szName[0] = 0;
    if (g_0000000141DEE978 && g_0000000141DEE980[nBucket])
    {
        if (g_0000000141DEE980[nBucket]->nClientId == nClientId)
        {
            g_0000000141DEE980[nBucket] = g_0000000141DEE980[nBucket]->pNextInTable;
        }
        else
        {
            D2ClientStrc* pEntry = g_0000000141DEE980[nBucket];
            while (pEntry->pNextInTable->nClientId != nClientId)
                pEntry = pEntry->pNextInTable;
            D2_ASSERT(pEntry->pNextInTable);
            pEntry->pNextInTable = pEntry->pNextInTable->pNextInTable;
        }
    }
    D2ClientStrc* pEntry = pGame->pClientList;
    D2ClientStrc* pRemoved = nullptr;
    if (pEntry)
    {
        if (pEntry->nClientId == nClientId)
        {
            pRemoved = pGame->pClientList;
            pGame->pClientList = pEntry->pListNext;
        }
        else
        {
            while (pEntry->pListNext)
            {
                if (pEntry->pListNext->nClientId == nClientId)
                    break;
                pEntry = pEntry->pListNext;
            }
            if (pEntry->pListNext)
            {
                pRemoved = pEntry->pListNext;
                pEntry->pListNext = pRemoved->pListNext;
            }
        }
    }
    if (!pRemoved)
        return;
    GAME_SendPlayerLeft(pGame, pRemoved);
    D2UnitStrc* pPlayer = CLIENTS_GetPlayer(pRemoved, false);
    if (pPlayer)
    {
        PARTY_LeaveParty(pGame, pPlayer);
        PLAYERPETS_FreeList(pGame, pPlayer);
        VENDORS_PlayerLeft(pGame, pPlayer, tCount);
        sub_000000014031B0F0(pGame, pPlayer);
        D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pPlayer);
        if (pRoom)
            sub_00000001401F79B0(pRoom, pPlayer->dwUnitType, pPlayer->id);
        Remove(pRemoved->pGame, pPlayer);
        sub_00000001402E8D30(pRemoved, nullptr, pRoom);
    }
    if (pRemoved->pRoom)
        DUNGEON_RemoveClient(pRemoved->pRoom, pRemoved);
    while (pRemoved->pFreeMessages)
    {
        Message_1402E9170* pMessage = pRemoved->pFreeMessages;
        pRemoved->pFreeMessages = pMessage->pNext;
        GetAllocator()->Free(pMessage);
    }
    Message_1402E9170* pMessage = CLIENTS_PopMessage(pRemoved);
    while (pMessage)
    {
        GetAllocator()->Free(pMessage);
        pMessage = CLIENTS_PopMessage(pRemoved);
    }
    sub_00000001402EA930(sub_000000014075F1C0(), reinterpret_cast<Object_1402EA930*>(pRemoved));
    --pGame->nClients;
}
