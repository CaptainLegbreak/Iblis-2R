// Runs 0x1413BDED0 on the member at +0x51A930 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x51A930];
    char tMember51A930;                                  // +0x51A930
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BDED0(void* pMember);   // 0x00000001413BDED0

// 0x000000014137FE80
void sub_000000014137FE80()
{
    sub_00000001413BDED0(&sub_000000014139DC70()->tMember51A930);
}
