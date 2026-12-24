// Makes an item magic: clears its affixes, seeds it from the given seed (keeping the seed for the caller), rolls its
// affixes into the request, sets the quality to magic (4) in the item and in the request, then finishes the item.
#include "D2Assert.h"

struct Seed_1402E08D0
{
    int nLow;                               // 0x00
    int nHigh;                              // 0x04
};

struct ItemData
{
    int quality;                            // 0x00
    Seed_1402E08D0 tSeed;                   // 0x04
    char pad0C[4];
    int nSeed;                              // 0x10
};

struct Unit
{
    unsigned type;                          // 0x00
    char gap4[12];
    ItemData* data;                         // 0x10
};

struct Owner
{
    Unit* unit;

    Unit* Current() const { return unit; }
};

struct Request_1402E08D0
{
    char pad00[0x40];
    int nQuality;                           // 0x40
};

inline ItemData* GetData(Unit* u) { return (u && u->type == 4 && u->data) ? u->data : nullptr; }
inline Seed_1402E08D0* GetSeed_1402E08D0(Unit* u) { if (u && u->type == 4 && u->data) return &u->data->tSeed; return nullptr; }
inline void InitSeed_1402E08D0(Seed_1402E08D0* pSeed, int nSeed) { pSeed->nLow = nSeed; pSeed->nHigh = 666; }
inline void SetItemSeed_1402E08D0(Unit* u, int nSeed) { D2_ASSERT(u); D2_ASSERT(u->type == 4); D2_ASSERT(u->data); u->data->nSeed = nSeed; }
inline void SetQuality_1402E08D0(Unit* u, int nQuality) { if (ItemData* data = GetData(u)) data->quality = nQuality; }

void sub_00000001402E04B0(Owner* self);   // 0x00000001402E04B0
void sub_00000001402E00C0(Unit* pItem, Request_1402E08D0* pRequest);   // 0x00000001402E00C0
void sub_00000001402DE8B0(Owner* self, Request_1402E08D0* pRequest);   // 0x00000001402DE8B0

// 0x00000001402E08D0
void sub_00000001402E08D0(void* pGame, Request_1402E08D0* pRequest, Owner* self, int* pSeed)
{
    sub_00000001402E04B0(self);
    int nSeed = *pSeed;
    SetItemSeed_1402E08D0(self->Current(), nSeed);
    Seed_1402E08D0* pItemSeed = GetSeed_1402E08D0(self->Current());
    InitSeed_1402E08D0(pItemSeed, nSeed);
    sub_00000001402E00C0(self->Current(), pRequest);
    SetQuality_1402E08D0(self->Current(), 4);
    pRequest->nQuality = 4;
    *pSeed = GetSeed_1402E08D0(self->Current())->nLow;
    sub_00000001402DE8B0(self, pRequest);
}
