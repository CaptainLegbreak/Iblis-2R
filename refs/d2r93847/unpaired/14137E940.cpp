// 0x000000014137E940  (D2R-only)
// Runs 0x1413BBA10 on the member at +0x50D230 of the block 0x14139DC70 returns, with both arguments (tail call).
// Written in the shape of the verified 0x1413792C0.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D230];
    char tMember50D230;                                  // +0x50D230
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BBA10(void* pMember, void* pFirst, void* pSecond);   // 0x00000001413BBA10

// 0x000000014137E940
void sub_000000014137E940(void* pFirst, void* pSecond)
{
    sub_00000001413BBA10(&sub_000000014139DC70()->tMember50D230, pFirst, pSecond);
}
