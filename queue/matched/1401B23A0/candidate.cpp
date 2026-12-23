#include <string.h>

// A 0xD0-byte plain record.
struct Record_1401B23A0
{
    int aData[0x34];
};

struct Owner_1401B23A0
{
    char pad00[0x38];
    Record_1401B23A0* pBegin;                   // 0x38
    Record_1401B23A0* pEnd;                     // 0x40

    void sub_00000001401B23A0(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two records.
// 0x00000001401B23A0
void Owner_1401B23A0::sub_00000001401B23A0(unsigned long long nFirst, unsigned long long nSecond)
{
    Record_1401B23A0& tSecond = pBegin[nSecond];
    Record_1401B23A0& tFirst = pBegin[nFirst];
    Record_1401B23A0 tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}
