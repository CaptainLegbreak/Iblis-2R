// Runs 0x141395850 on the member at +0x50D468 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_0000000141395850(void* pMember);   // 0x0000000141395850

// 0x000000014137AB30
void sub_000000014137AB30()
{
    sub_0000000141395850(&sub_000000014139DC70()->tMember50D468);
}
