// Runs 0x1413BD280 on the member at +0x558D78 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x558D78];
    char tMember558D78;                                  // +0x558D78
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BD280(void* pMember, void* pArg);   // 0x00000001413BD280

// 0x000000014137FB10
void sub_000000014137FB10(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413BD280(&pRecord->tMember558D78, pArg);
}
