// Runs 0x1413BB9D0 with the value on the member at +0x50D230 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D230];
    char tMember50D230;                                  // +0x50D230
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BB9D0(void* pMember, unsigned char nValue);   // 0x00000001413BB9D0

// 0x000000014137E650
void sub_000000014137E650(unsigned char nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413BB9D0(&pRecord->tMember50D230, nValue);
}
