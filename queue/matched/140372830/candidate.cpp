#include "D2Assert.h"
typedef unsigned char uint8_t;

struct Record_14026DF10
{
    char pad0[0x14C];
    unsigned short wFirst;                  // 0x14C
    unsigned short wLast;                   // 0x14E
};
Record_14026DF10* sub_000000014026DF10(uint8_t nVersion, int bHigh, int nId, int nLevel); // 0x000000014026DF10

struct Slot_140372830
{
    int nUsed;                              // 0x00
    int nValid;                             // 0x04
    char pad8[8];
};
struct SlotList_140372830
{
    char pad0[8];
    Slot_140372830 aSlots[1];               // 0x08
};
struct Request_140372830
{
    char pad0[0x18];
    SlotList_140372830* pSlots;             // 0x18
    void* pResult;                          // 0x20
};
struct Owner_140372830
{
    char pad0[0x104];
    uint8_t nLevel;                         // 0x104
    char pad105;
    uint8_t nVersion;                       // 0x106
};
void sub_000000014036FC30(Owner_140372830* pOwner, unsigned short nId, Request_140372830* pRequest); // 0x14036FC30

// 0x140372830
void sub_0000000140372830(Owner_140372830* pOwner, short nId, Request_140372830* pRequest)
{
    SlotList_140372830* pSlots = pRequest->pSlots;
    int nFree = 0;
    Record_14026DF10* pRecord = sub_000000014026DF10(pOwner->nVersion, pOwner->nVersion != 1, nId, pOwner->nLevel);
    D2_ASSERT(pRecord);
    int nCount = pRecord->wLast - pRecord->wFirst + 1;
    D2_ASSERT(nCount != -1);
    for (int i = 0; i < nCount; ++i) {
        if (pSlots->aSlots[i].nValid && !pSlots->aSlots[i].nUsed)
            ++nFree;
    }
    if (!nFree) {
        pRequest->pResult = nullptr;
        sub_000000014036FC30(pOwner, nId, pRequest);
    }
}
