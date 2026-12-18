// Runs 0x1413B1D40 with the value on the member at +0x50FE28 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50FE28];
    char tMember50FE28;                                  // +0x50FE28
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413B1D40(void* pMember, int nValue);   // 0x00000001413B1D40

// 0x000000014137C360
void sub_000000014137C360(int nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413B1D40(&pRecord->tMember50FE28, nValue);
}
