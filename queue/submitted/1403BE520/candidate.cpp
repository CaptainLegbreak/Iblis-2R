#include "D2Assert.h"
typedef unsigned char uint8_t;

struct Record_1402B5C90
{
    char pad0[0x14C];
    unsigned short wFirst;                  // 0x14C
    unsigned short wLast;                   // 0x14E
};
Record_1402B5C90* sub_00000001402B5C90(uint8_t nVersion, int bHigh, int nId, int nLevel); // 0x00000001402B5C90

struct Slot_1403BE520
{
    int nUsed;                              // 0x00
    int nValid;                             // 0x04
    char pad8[8];
};
struct SlotList_1403BE520
{
    char pad0[8];
    Slot_1403BE520 aSlots[1];               // 0x08
};
struct Request_1403BE520
{
    char pad0[0x18];
    SlotList_1403BE520* pSlots;             // 0x18
    void* pResult;                          // 0x20
};
struct Owner_1403BE520
{
    char pad0[0x104];
    uint8_t nLevel;                         // 0x104
    char pad105;
    uint8_t nVersion;                       // 0x106
};
void sub_00000001403BB960(Owner_1403BE520* pOwner, unsigned short nId, Request_1403BE520* pRequest); // 0x1403BB960

// 0x1403BE520
void sub_00000001403BE520(Owner_1403BE520* pOwner, short nId, Request_1403BE520* pRequest)
{
    SlotList_1403BE520* pSlots = pRequest->pSlots;
    int nFree = 0;
    Record_1402B5C90* pRecord = sub_00000001402B5C90(pOwner->nVersion, pOwner->nVersion != 1, nId, pOwner->nLevel);
    D2_ASSERT(pRecord);
    int nCount = pRecord->wLast - pRecord->wFirst + 1;
    D2_ASSERT(nCount != -1);
    for (int i = 0; i < nCount; ++i) {
        if (pSlots->aSlots[i].nValid && !pSlots->aSlots[i].nUsed)
            ++nFree;
    }
    if (!nFree) {
        pRequest->pResult = nullptr;
        sub_00000001403BB960(pOwner, nId, pRequest);
    }
}
