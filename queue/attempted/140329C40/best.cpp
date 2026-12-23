#include "D2Assert.h"

struct ItemData_140329C40
{
    int nQuality;                           // 0x00
    int aSeed[2];                           // 0x04
    char unk0x0C[4];
    int nItemSeed;                          // 0x10
};
struct Unit
{
    int type;                               // 0x00
    char unk0x04[0x0C];
    ItemData_140329C40* data;               // 0x10
};
struct Owner
{
    Unit* unit;
    Unit* Current() const { return unit; }
};
struct Request_140329D90
{
    char unk0x00[0x40];
    int nQuality;                           // 0x40
};

void sub_0000000140329970(Owner* self);   // 0x0000000140329970
void sub_0000000140329580(Unit* pItem, Request_140329D90* pRequest);   // 0x0000000140329580
unsigned short sub_0000000140275C80(Unit* item);   // 0x0000000140275C80
void sub_00000001403CD750(Unit* pItem, Request_140329D90* pRequest);   // 0x00000001403CD750

inline ItemData_140329C40* GetData(Unit* u) { return u && u->type == 4 && u->data ? u->data : nullptr; }
inline int* GetSeed(Unit* u) { return u && u->type == 4 && u->data ? u->data->aSeed : nullptr; }
inline void SetItemSeed(Unit* u, int nSeed)
{
    D2_ASSERT(u);
    D2_ASSERT(u->type == 4);
    D2_ASSERT(u->data);
    u->data->nItemSeed = nSeed;
}
inline void SetQuality(Unit* u, int nQuality)
{
    if (ItemData_140329C40* pData = GetData(u))
        pData->nQuality = nQuality;
}
inline void InitSeed(int* pSeed, int nSeed)
{
    pSeed[0] = nSeed;
    pSeed[1] = 666;
}

// Rolls an item again from a seed as one of quality 3 and gives the seed it ended on back.
// 0x0000000140329C40
void sub_0000000140329C40(void* pGame, Request_140329D90* pRequest, Owner* pOwner, int* pSeed)
{
    sub_0000000140329970(pOwner);
    const int nSeed = *pSeed;
    SetItemSeed(pOwner->Current(), nSeed);
    InitSeed(GetSeed(pOwner->Current()), nSeed);
    sub_0000000140329580(pOwner->Current(), pRequest);
    SetQuality(pOwner->Current(), 3);
    pRequest->nQuality = 3;
    Unit* const pItem = pOwner->Current();
    *pSeed = *GetSeed(pItem);
    sub_0000000140275C80(pItem);
    sub_00000001403CD750(pItem, pRequest);
}
