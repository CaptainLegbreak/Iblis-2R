// 0x000000014145F9A0  D2CMP\src\CelCmp.cpp
// D2R-only (D2CMP): a field (+0x14) of a cel-compression record that must be of kind 6 (asserted).
#include "D2Assert.h"

struct sub_000000014145F9A0_Record
{
    int nKind;                                         // +0x00
    char _unk0x04[0x14 - 0x04];
    int n14;                                         // +0x14
};

// 0x000000014145F9A0
int sub_000000014145F9A0(sub_000000014145F9A0_Record* pRecord)
{
#line 941 "D2CMP\\src\\CelCmp.cpp"
    D2_ASSERT(pRecord->nKind == 6);
    return pRecord->n14;
}
