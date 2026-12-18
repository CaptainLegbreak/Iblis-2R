// Runs 0x14138D0A0 on the member at +0x510300 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x510300];
    char tMember510300;                                  // +0x510300
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014138D0A0(void* pMember, void* pArg);   // 0x000000014138D0A0

// 0x000000014137F950
void sub_000000014137F950(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_000000014138D0A0(&pRecord->tMember510300, pArg);
}
