// Returns the value 0x1413BD240 writes for the member at +0x558D78 of the block 0x14139DC70 returns.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x558D78];
    char tMember558D78;                              // +0x558D78
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void** sub_00000001413BD240(void* pMember, void** ppResult);   // 0x00000001413BD240

// 0x000000014137FAE0
void* sub_000000014137FAE0()
{
    void* pResult;
    return *sub_00000001413BD240(&sub_000000014139DC70()->tMember558D78, &pResult);
}
