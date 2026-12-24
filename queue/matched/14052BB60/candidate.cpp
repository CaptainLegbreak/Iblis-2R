#include <utility>
#include <string.h>

// A 0xB4-byte plain record.
struct Data_14052BB60
{
    int a00, a04, a08, a0C, a10, a14, a18, a1C, a20, a24, a28, a2C, a30, a34, a38, a3C;
    int a40, a44, a48, a4C, a50, a54, a58, a5C, a60, a64, a68, a6C, a70, a74, a78, a7C;
    int a80, a84, a88, a8C, a90, a94, a98, a9C, aA0, aA4, aA8, aAC, aB0;
};

struct Record_14052BB60
{
    Data_14052BB60 tData;


};

struct Owner_14052BB60
{
    char pad00[0x38];
    Record_14052BB60* pBegin;                   // 0x38
    Record_14052BB60* pEnd;                     // 0x40

    void sub_000000014052BB60(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place; the container copies plain records bytewise through a
// local.
// 0x000000014052BB60
void Owner_14052BB60::sub_000000014052BB60(unsigned long long nIndex)
{
    Record_14052BB60 tLast;
    memcpy(&tLast, pEnd - 1, sizeof(tLast));
    memcpy(pBegin + nIndex, &tLast, sizeof(tLast));
    --pEnd;
}
