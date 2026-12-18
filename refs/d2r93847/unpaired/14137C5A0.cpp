// Runs 0x1413B6FC0 on the member at +0x549CB0 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x549CB0];
    char tMember549CB0;                                  // +0x549CB0
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413B6FC0(void* pMember);   // 0x00000001413B6FC0

// 0x000000014137C5A0
void sub_000000014137C5A0()
{
    sub_00000001413B6FC0(&sub_000000014139DC70()->tMember549CB0);
}
