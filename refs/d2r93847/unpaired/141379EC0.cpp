// Runs 0x141396C30 on the member at +0x50D468 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_0000000141396C30(void* pMember, void* pArg);   // 0x0000000141396C30

// 0x0000000141379EC0
void sub_0000000141379EC0(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_0000000141396C30(&pRecord->tMember50D468, pArg);
}
