// Makes an item magic: clears its affixes, seeds it from the given seed (keeping the seed for the caller), rolls its
// affixes into the request, sets the quality to magic (4) in the item and in the request, then finishes the item.
#include "D2Assert.h"

struct Seed_140329D90
{
    int nLow;                               // 0x00
    int nHigh;                              // 0x04
};

struct ItemData
{
    int quality;                            // 0x00
    Seed_140329D90 tSeed;                   // 0x04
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

struct Request_140329D90
{
    char pad00[0x40];
    int nQuality;                           // 0x40
};

inline ItemData* GetData(Unit* u) { return (u && u->type == 4 && u->data) ? u->data : nullptr; }
inline Seed_140329D90* GetSeed_140329D90(Unit* u) { if (u && u->type == 4 && u->data) return &u->data->tSeed; return nullptr; }
inline void InitSeed_140329D90(Seed_140329D90* pSeed, int nSeed) { pSeed->nLow = nSeed; pSeed->nHigh = 666; }
inline void SetItemSeed_140329D90(Unit* u, int nSeed) { D2_ASSERT(u); D2_ASSERT(u->type == 4); D2_ASSERT(u->data); u->data->nSeed = nSeed; }
inline void SetQuality_140329D90(Unit* u, int nQuality) { if (ItemData* data = GetData(u)) data->quality = nQuality; }

void sub_0000000140329970(Owner* self);   // 0x0000000140329970
void sub_0000000140329580(Unit* pItem, Request_140329D90* pRequest);   // 0x0000000140329580
void sub_0000000140327DA0(Owner* self, Request_140329D90* pRequest);   // 0x0000000140327DA0

// 0x0000000140329D90
void sub_0000000140329D90(void* pGame, Request_140329D90* pRequest, Owner* self, int* pSeed)
{
    sub_0000000140329970(self);
    int nSeed = *pSeed;
    SetItemSeed_140329D90(self->Current(), nSeed);
    Seed_140329D90* pItemSeed = GetSeed_140329D90(self->Current());
    InitSeed_140329D90(pItemSeed, nSeed);
    sub_0000000140329580(self->Current(), pRequest);
    SetQuality_140329D90(self->Current(), 4);
    pRequest->nQuality = 4;
    *pSeed = GetSeed_140329D90(self->Current())->nLow;
    sub_0000000140327DA0(self, pRequest);
}
