// Runs 0x141393EC0 on the member at +0x50D468 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_0000000141393EC0(void* pMember);   // 0x0000000141393EC0

// 0x00000001413792C0
void sub_00000001413792C0()
{
    sub_0000000141393EC0(&sub_000000014139DC70()->tMember50D468);
}
