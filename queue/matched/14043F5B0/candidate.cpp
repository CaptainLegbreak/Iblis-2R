#include "D2Assert.h"

struct Record_14043F5B0
{
    char _unk0x00[0x2C];
    unsigned char nFlags2C;                 // 0x2C
    unsigned char nFlags2D;                 // 0x2D
};

struct Owner_14043F5B0
{
    char _unk0x00[0x14];
    unsigned char nMode;                    // 0x14
};

// 0x000000014043F5B0
bool sub_000000014043F5B0(Owner_14043F5B0* pOwner, unsigned short wId, void* pUnused, Record_14043F5B0** ppRecord)
{
    D2_ASSERT(ppRecord);
    Record_14043F5B0* pRecord = *ppRecord;
    if ((!(pRecord->nFlags2C & 1) && wId == 0xFF && pOwner->nMode == 1) || (pRecord->nFlags2D & 8))
        return true;
    return false;
}
