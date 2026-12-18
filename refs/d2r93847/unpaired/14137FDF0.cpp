// Runs 0x1413BDE00 on the member at +0x51A930 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x51A930];
    char tMember51A930;                                  // +0x51A930
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BDE00(void* pMember);   // 0x00000001413BDE00

// 0x000000014137FDF0
void sub_000000014137FDF0()
{
    sub_00000001413BDE00(&sub_000000014139DC70()->tMember51A930);
}
