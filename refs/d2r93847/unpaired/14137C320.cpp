// Runs 0x1413B1230 on the member at +0x50FE28 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50FE28];
    char tMember50FE28;                                  // +0x50FE28
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413B1230(void* pMember);   // 0x00000001413B1230

// 0x000000014137C320
void sub_000000014137C320()
{
    sub_00000001413B1230(&sub_000000014139DC70()->tMember50FE28);
}
