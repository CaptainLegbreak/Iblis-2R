#include "D2Assert.h"

struct Entry_140387020;
typedef bool (*Check_140387020)(Entry_140387020* pEntry, int nId);

struct Entry_140387020
{
    int nId;                                // 0x000
    char unk0x004[0x304];
    Check_140387020 pfnCheck;               // 0x308
    Entry_140387020* pNext;                 // 0x310
};

struct EntryList_140387020
{
    Entry_140387020* pFirst;                // 0x00
};

struct Game_140387020
{
    char unk0x0000[0x21D8];
    EntryList_140387020* pEntries;          // 0x21D8
};

struct Request_140387020
{
    char unk0x00[0x8];
    Game_140387020* pGame;                  // 0x08
    char unk0x10[0x1];
    unsigned char bPending;                 // 0x11
    char unk0x12[0x2];
    unsigned char nKind;                    // 0x14
    char unk0x15[0x3];
    int nEntryId;                           // 0x18
};

// For kind-5 requests (and any request no longer pending) runs the check of the game entry the request
// names; other pending requests pass. Returns false when the entry does not exist.
// 0x0000000140387020
bool sub_0000000140387020(Request_140387020* pRequest)
{
    if (pRequest->nKind != 5 && pRequest->bPending)
        return true;
    int nId = pRequest->nEntryId;
    Entry_140387020* pEntry = (Entry_140387020*)pRequest->pGame->pEntries;
    D2_ASSERT(nId >= 0);
    if (pEntry)
    {
        for (pEntry = ((EntryList_140387020*)pEntry)->pFirst; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->nId == nId)
                return pEntry->pfnCheck(pEntry, nId);
        }
    }
    return false;
}
