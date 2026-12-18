// 0x000000014145F9E0  D2CMP\src\CelCmp.cpp
// D2R-only (D2CMP): a field (+0x10) of a cel-compression record that must be of kind 6 (asserted).
#include "D2Assert.h"

struct sub_000000014145F9E0_Record
{
    int nKind;                                         // +0x00
    char _unk0x04[0x10 - 0x04];
    int n10;                                         // +0x10
};

// 0x000000014145F9E0
int sub_000000014145F9E0(sub_000000014145F9E0_Record* pRecord)
{
#line 926 "D2CMP\\src\\CelCmp.cpp"
    D2_ASSERT(pRecord->nKind == 6);
    return pRecord->n10;
}
