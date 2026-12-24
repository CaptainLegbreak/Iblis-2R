#include <string.h>

// A 0xD0-byte plain record.
struct Record_140174910
{
    int aData[0x34];
};

struct Owner_140174910
{
    char pad00[0x38];
    Record_140174910* pBegin;                   // 0x38
    Record_140174910* pEnd;                     // 0x40

    void sub_0000000140174910(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place; the container copies plain records bytewise through a
// local.
// 0x0000000140174910
void Owner_140174910::sub_0000000140174910(unsigned long long nIndex)
{
    Record_140174910 tLast;
    memcpy(&tLast, pEnd - 1, sizeof(tLast));
    memcpy(pBegin + nIndex, &tLast, sizeof(tLast));
    --pEnd;
}
