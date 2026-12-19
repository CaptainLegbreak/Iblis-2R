#include "D2Assert.h"
// Actual verified hash-bucket helper; internal noinline linkage exposes preserved registers. Compared independently if target matches.
namespace {
// Returns the head of the unit hash bucket for a unit type and GUID (128 buckets per type), or null for an unknown
// type. The game keeps the lists in the order players, monsters, objects, items, missiles.
struct D2UnitStrc;
struct D2GameStrc
{
    char _unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

__declspec(noinline)
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

struct Client {char pad[0x2a8];D2UnitStrc* unit;};
struct Player {char pad[0xf0];Client* client;int ownerId;};
struct D2UnitStrc {int dwUnitType;char pad4[4];int dwUnitId;char padc[4];Player* player;char pad18[0xc0];D2GameStrc* game;char pade0[0x78];D2UnitStrc* nextBucket;D2UnitStrc* nextRoom;};
unsigned long long sub_000000014039F4B0(D2UnitStrc*,int); // 0x000000014039F4B0
// Non-original ordinary query helper combines the real bucket lookup and nearby-player query; it calls the query only on an actual matching unit.
inline unsigned long long CountOwnedNearby(D2UnitStrc* u,int id){auto game=u->game;D2_ASSERT(game);auto list=sub_0000000140377260(1,game,static_cast<unsigned>(id));if(list){for(auto p=*list;p;p=p->nextBucket)if(p->dwUnitId==id)return sub_000000014039F4B0(p,u->dwUnitId);}return 0;}
// 0x000000014039F860
bool sub_000000014039F860(D2UnitStrc* u){if(!u||u->dwUnitType!=0)return false;auto player=u->player;auto client=player->client;if(!client||client->unit!=u)return false;const auto id=player->ownerId;if(id==-1)return false;return CountOwnedNearby(u,id)!=0;}
}
