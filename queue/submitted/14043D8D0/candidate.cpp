#include "D2Assert.h"

struct Record_14043D8D0
{
    char unk0x00[0x2A];
    unsigned char nFlags;                   // 0x2A
};

struct Holder_14043D8D0
{
    Record_14043D8D0* pRecord;              // 0x00
};

struct Context_14043D8D0
{
    char unk0x00[0x14];
    unsigned char nMode;                    // 0x14
    char unk0x15[0x2C - 0x15];
    unsigned char bLocked;                  // 0x2C
};

// True when the event id is allowed for this context: 0xFF needs mode 1; 0xF5 needs record flag 0x10 and an unlocked context.
// Record flag 1 blocks every id.
// 0x000000014043D8D0
bool sub_000000014043D8D0(Context_14043D8D0* pContext, unsigned short nId, void* pUnused, Holder_14043D8D0* pHolder)
{
    D2_ASSERT(pHolder);

    const unsigned char nFlags = pHolder->pRecord->nFlags;
    if (nFlags & 1)
        return false;

    if (nId == 0xFF)
    {
        if (pContext->nMode == 1)
            return true;
    }
    else if (nId == 0xF5 && (nFlags & 0x10) && !pContext->bLocked)
    {
        return true;
    }

    return false;
}
