// Runs 0x1413A3540 on the member at +0x510258 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x510258];
    char tMember510258;                                  // +0x510258
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413A3540(void* pMember);   // 0x00000001413A3540

// 0x000000014137D440
void sub_000000014137D440()
{
    sub_00000001413A3540(&sub_000000014139DC70()->tMember510258);
}
