// Runs 0x14138A0C0 on the member at +0x510300 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x510300];
    char tMember510300;                                  // +0x510300
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014138A0C0(void* pMember);   // 0x000000014138A0C0

// 0x00000001413797E0
void sub_00000001413797E0()
{
    sub_000000014138A0C0(&sub_000000014139DC70()->tMember510300);
}
