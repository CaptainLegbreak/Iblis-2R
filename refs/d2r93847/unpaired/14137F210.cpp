// 0x000000014137F210  (D2R-only)
// Runs 0x1413894F0 on the member at +0x510300 of the block 0x14139DC70 returns, with both arguments (tail call).
// Written in the shape of the verified 0x1413792C0.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x510300];
    char tMember510300;                                  // +0x510300
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413894F0(void* pMember, void* pFirst, void* pSecond);   // 0x00000001413894F0

// 0x000000014137F210
void sub_000000014137F210(void* pFirst, void* pSecond)
{
    sub_00000001413894F0(&sub_000000014139DC70()->tMember510300, pFirst, pSecond);
}
