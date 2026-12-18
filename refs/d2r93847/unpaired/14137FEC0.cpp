// Runs 0x1413BE140 with the value on the member at +0x51A930 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x51A930];
    char tMember51A930;                                  // +0x51A930
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BE140(void* pMember, unsigned char nValue);   // 0x00000001413BE140

// 0x000000014137FEC0
void sub_000000014137FEC0(unsigned char nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413BE140(&pRecord->tMember51A930, nValue);
}
