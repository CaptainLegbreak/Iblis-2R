// Runs 0x1413C03A0 on the member at +0x50D088 of the block 0x14139DC70 returns (tail call).

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D088];
    char tMember50D088;                                  // +0x50D088
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413C03A0(void* pMember);   // 0x00000001413C03A0

// 0x0000000141380810
void sub_0000000141380810()
{
    sub_00000001413C03A0(&sub_000000014139DC70()->tMember50D088);
}
