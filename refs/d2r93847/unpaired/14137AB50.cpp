// D2FriendsService.cpp: runs 0x141379650 on what 0x141396370 returns for the member at +0x50D468 of the block
// 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                              // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
int sub_0000000141396370(void* pMember);   // 0x0000000141396370
void sub_0000000141379650(int nValue);   // 0x0000000141379650

// 0x000000014137AB50
void sub_000000014137AB50()
{
    sub_0000000141379650(sub_0000000141396370(&sub_000000014139DC70()->tMember50D468));
}
