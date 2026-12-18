// Runs 0x1413ACC70 on the member at +0x51AA50 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x51AA50];
    char tMember51AA50;                                  // +0x51AA50
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413ACC70(void* pMember);   // 0x00000001413ACC70

// 0x000000014137D460
void sub_000000014137D460()
{
    sub_00000001413ACC70(&sub_000000014139DC70()->tMember51AA50);
}
