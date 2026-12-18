// 0x000000014137CA80  (D2R-only)
// Runs 0x141395720 on the member at +0x50D468 of the block 0x14139DC70 returns, with both arguments (tail call).
// Written in the shape of the verified 0x1413792C0.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_0000000141395720(void* pMember, void* pFirst, void* pSecond);   // 0x0000000141395720

// 0x000000014137CA80
void sub_000000014137CA80(void* pFirst, void* pSecond)
{
    sub_0000000141395720(&sub_000000014139DC70()->tMember50D468, pFirst, pSecond);
}
