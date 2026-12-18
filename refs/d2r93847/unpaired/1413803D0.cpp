// Runs 0x1413BFC80 on the member at +0x50D060 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D060];
    char tMember50D060;                                  // +0x50D060
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BFC80(void* pMember);   // 0x00000001413BFC80

// 0x00000001413803D0
void sub_00000001413803D0()
{
    sub_00000001413BFC80(&sub_000000014139DC70()->tMember50D060);
}
