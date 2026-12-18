// What 0x1413C0320 returns for the member at +0x50D088 of the block 0x14139DC70 returns, widened to 64 bits.

struct sub_000000014139DC70_Record
{
    char _unk0x000000[0x50D088];
    char tMember50D088;                              // +0x50D088
};

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
unsigned int sub_00000001413C0320(void* pMember);   // 0x00000001413C0320

// 0x0000000141380550
unsigned long long sub_0000000141380550()
{
    return sub_00000001413C0320(&sub_000000014139DC70()->tMember50D088);
}
