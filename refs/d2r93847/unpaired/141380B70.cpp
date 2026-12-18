// Runs 0x1413965A0 on the member at +0x50D468 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413965A0(void* pMember, void* pArg);   // 0x00000001413965A0

// 0x0000000141380B70
void sub_0000000141380B70(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413965A0(&pRecord->tMember50D468, pArg);
}
