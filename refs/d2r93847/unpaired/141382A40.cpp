// Runs 0x1413BB970 with the id on the member at +0x50D230 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D230];
    char tMember50D230;                              // +0x50D230
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BB970(void* pMember, unsigned short nId);   // 0x00000001413BB970

// 0x0000000141382A40
void sub_0000000141382A40(unsigned short nId)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413BB970(&pRecord->tMember50D230, nId);
}
