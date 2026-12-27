#include "D2Assert.h"

struct UNIT
{
    char _unk0x00[0x30];
    int dwGameVersion;                      // 0x30
};

// 0x00000001409F4D90
int UnitGetDwGameVersion(UNIT* hUnit)
{
#line 812 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(hUnit);
    return hUnit->dwGameVersion;
}
