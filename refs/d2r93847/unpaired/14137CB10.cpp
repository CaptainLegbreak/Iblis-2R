// Runs 0x141395BA0 on the member at +0x50D468 of the block 0x14139DC70 returns, with the object and the argument;
// returns the object.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D468];
    char tMember50D468;                                  // +0x50D468
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_0000000141395BA0(void* pMember, void* pObject, void* pArg);   // 0x0000000141395BA0

// 0x000000014137CB10
void* sub_000000014137CB10(void* pObject, void* pArg)
{
    sub_0000000141395BA0(&sub_000000014139DC70()->tMember50D468, pObject, pArg);
    return pObject;
}
