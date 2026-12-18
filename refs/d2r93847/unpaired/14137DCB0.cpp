// Runs 0x141397780 on the member at +0x50D468 of the block 0x14139DC70 returns, with the value 0x140D21EC0 reads
// from the object.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
int sub_0000000140D21EC0(void* pObject);   // 0x0000000140D21EC0
void sub_0000000141397780(void* pMember, int nValue);   // 0x0000000141397780

// 0x000000014137DCB0
void sub_000000014137DCB0(void* pObject)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_0000000141397780(&pRecord->tMember50D468, sub_0000000140D21EC0(pObject));
}
