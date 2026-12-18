// Runs 0x1413B9D00 with the value on the member at +0x549CB0 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x549CB0];
    char tMember549CB0;                                  // +0x549CB0
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413B9D00(void* pMember, unsigned char nValue);   // 0x00000001413B9D00

// 0x000000014137DC80
void sub_000000014137DC80(unsigned char nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413B9D00(&pRecord->tMember549CB0, nValue);
}
