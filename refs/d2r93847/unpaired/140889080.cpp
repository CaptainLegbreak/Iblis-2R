// 0x0000000140889080  passes the 16-byte pair at +0x558 by value, with the pointer at +0x580
// D2R-only: hands the two words at +0x558/+0x560 (a pointer and a size) as one by-value pair to 0x1405F6E90,
// together with the pointer at +0x580.

struct D2Pair1405F6E90Strc
{
    void* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
};

struct D2Owner140889080Strc
{
    char _unk0x000[0x558];
    void* pData;                                       // +0x558
    unsigned long long nSize;                          // +0x560
    char _unk0x568[0x18];
    void* pTarget;                                     // +0x580
};

void sub_00000001405F6E90(D2Pair1405F6E90Strc tPair, void* pTarget);   // 0x00000001405F6E90

// 0x0000000140889080
void sub_0000000140889080(D2Owner140889080Strc* pOwner)
{
    D2Pair1405F6E90Strc tPair = { pOwner->pData, pOwner->nSize };
    sub_00000001405F6E90(tPair, pOwner->pTarget);
}
