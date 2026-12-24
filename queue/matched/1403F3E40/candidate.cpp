#include "D2Assert.h"

struct Record_1403F3E40
{
    char _unk0x00[0x2C];
    unsigned char nFlags2C;                 // 0x2C
    unsigned char nFlags2D;                 // 0x2D
};

struct Owner_1403F3E40
{
    char _unk0x00[0x14];
    unsigned char nMode;                    // 0x14
};

// 0x00000001403F3E40
bool sub_00000001403F3E40(Owner_1403F3E40* pOwner, unsigned short wId, void* pUnused, Record_1403F3E40** ppRecord)
{
    D2_ASSERT(ppRecord);
    Record_1403F3E40* pRecord = *ppRecord;
    if ((!(pRecord->nFlags2C & 1) && wId == 0xFF && pOwner->nMode == 1) || (pRecord->nFlags2D & 8))
        return true;
    return false;
}
