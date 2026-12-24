#include "D2Assert.h"

struct ItemData_1402E0780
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
    ItemData_1402E0780* data;               // 0x10
};
struct Owner
{
    Unit* unit;
    Unit* Current() const { return unit; }
};
struct Request_1402E08D0
{
    char unk0x00[0x40];
    int nQuality;                           // 0x40
};

void sub_00000001402E04B0(Owner* self);   // 0x00000001402E04B0
void sub_00000001402E00C0(Unit* pItem, Request_1402E08D0* pRequest);   // 0x00000001402E00C0
unsigned short sub_000000014022EFB0(Unit* item);   // 0x000000014022EFB0
void sub_0000000140381B10(Unit* pItem, Request_1402E08D0* pRequest);   // 0x0000000140381B10

inline ItemData_1402E0780* GetData(Unit* u) { return u && u->type == 4 && u->data ? u->data : nullptr; }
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
    if (ItemData_1402E0780* pData = GetData(u))
        pData->nQuality = nQuality;
}
inline void InitSeed(int* pSeed, int nSeed)
{
    pSeed[0] = nSeed;
    pSeed[1] = 666;
}

// Rolls an item again from a seed as one of quality 3 and gives the seed it ended on back.
// 0x00000001402E0780
void sub_00000001402E0780(void* pGame, Request_1402E08D0* pRequest, Owner* pOwner, int* pSeed)
{
    sub_00000001402E04B0(pOwner);
    const int nSeed = *pSeed;
    SetItemSeed(pOwner->Current(), nSeed);
    InitSeed(GetSeed(pOwner->Current()), nSeed);
    sub_00000001402E00C0(pOwner->Current(), pRequest);
    SetQuality(pOwner->Current(), 3);
    pRequest->nQuality = 3;
    Unit* const pItem = pOwner->Current();
    *pSeed = *GetSeed(pItem);
    sub_000000014022EFB0(pItem);
    sub_0000000140381B10(pItem, pRequest);
}
