// Runs 0x1413BE4F0 on the member at +0x50D060 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D060];
    char tMember50D060;                                  // +0x50D060
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BE4F0(void* pMember);   // 0x00000001413BE4F0

// 0x0000000141420D90
void sub_0000000141420D90()
{
    sub_00000001413BE4F0(&sub_000000014139DC70()->tMember50D060);
}
