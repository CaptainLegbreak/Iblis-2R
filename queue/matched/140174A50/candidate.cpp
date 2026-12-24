#include <string.h>

// A 0xD0-byte plain record.
struct Record_140174A50
{
    int aData[0x34];
};

struct Owner_140174A50
{
    char pad00[0x38];
    Record_140174A50* pBegin;                   // 0x38
    Record_140174A50* pEnd;                     // 0x40

    void sub_0000000140174A50(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two records.
// 0x0000000140174A50
void Owner_140174A50::sub_0000000140174A50(unsigned long long nFirst, unsigned long long nSecond)
{
    Record_140174A50& tSecond = pBegin[nSecond];
    Record_140174A50& tFirst = pBegin[nFirst];
    Record_140174A50 tTemp = tFirst;
    tFirst = tSecond;
    tSecond = tTemp;
}
