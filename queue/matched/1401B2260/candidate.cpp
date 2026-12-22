#include <string.h>

// A 0xD0-byte plain record.
struct Record_1401B2260
{
    int aData[0x34];
};

struct Owner_1401B2260
{
    char pad00[0x38];
    Record_1401B2260* pBegin;                   // 0x38
    Record_1401B2260* pEnd;                     // 0x40

    void sub_00000001401B2260(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place; the container copies plain records bytewise through a
// local.
// 0x00000001401B2260
void Owner_1401B2260::sub_00000001401B2260(unsigned long long nIndex)
{
    Record_1401B2260 tLast;
    memcpy(&tLast, pEnd - 1, sizeof(tLast));
    memcpy(pBegin + nIndex, &tLast, sizeof(tLast));
    --pEnd;
}
