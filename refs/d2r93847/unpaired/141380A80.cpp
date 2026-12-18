// Runs 0x1413C1380 with the value on the member at +0x50D088 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D088];
    char tMember50D088;                                  // +0x50D088
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413C1380(void* pMember, int nValue);   // 0x00000001413C1380

// 0x0000000141380A80
void sub_0000000141380A80(int nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413C1380(&pRecord->tMember50D088, nValue);
}
