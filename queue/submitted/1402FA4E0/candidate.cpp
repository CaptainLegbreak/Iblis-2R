#include "D2Assert.h"

// 0x00000001402FA4E0  swaps the record's animation entry for the matching one unless it is already in mode 0x62 or the wanted mode

struct Entry_1402FA4E0
{
    char unk0x00[0x2C];
    int nId;                                // 0x2C
    char unk0x30[0x5C - 0x30];
    unsigned char nMode;                    // 0x5C
};

struct Record_1402FA4E0
{
    char unk0x00[0x20];
    Entry_1402FA4E0* pEntry;                // 0x20
};

Entry_1402FA4E0* sub_00000001402A1A60(unsigned char nType, int nId, unsigned char nMode);   // 0x00000001402A1A60

// 0x00000001402FA4E0
void sub_00000001402FA4E0(unsigned char nType, Record_1402FA4E0* pRecord, int nAction)
{
    D2_ASSERT(pRecord);
    Entry_1402FA4E0* pEntry = pRecord->pEntry;
    D2_ASSERT(pEntry);
    unsigned char nMode = pEntry->nMode;
    if (nMode == 0x62)
        return;
    unsigned char nWanted = nAction == 11 ? 0x72 : 0x6C;
    if (nMode == nWanted)
        return;
    pRecord->pEntry = sub_00000001402A1A60(nType, pEntry->nId, nWanted);
}
