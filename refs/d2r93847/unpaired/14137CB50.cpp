// Runs 0x1413A98E0 on the member at +0x51AA50 of the block 0x14139DC70 returns, with the argument.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x51AA50];
    char tMember51AA50;                                  // +0x51AA50
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413A98E0(void* pMember, void* pArg);   // 0x00000001413A98E0

// 0x000000014137CB50
void sub_000000014137CB50(void* pArg)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_00000001413A98E0(&pRecord->tMember51AA50, pArg);
}
