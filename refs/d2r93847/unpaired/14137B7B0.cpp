// Runs 0x1413977A0 with the value on the member at +0x50D468 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413977A0(void* pMember, int nValue);   // 0x00000001413977A0

// 0x000000014137B7B0
void sub_000000014137B7B0(int nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413977A0(&pRecord->tMember50D468, nValue);
}
