// Forwards (pFirst, pSecond) to 0x141394780 for the member at +0x50D468 of 0x14139DC70's record. Written from the
// disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_0000000141394780(void* pMember, void* pFirst, void* pSecond);   // 0x0000000141394780

// 0x000000014137C520
void sub_000000014137C520(void* pFirst, void* pSecond)
{
    sub_0000000141394780(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x50D468, pFirst, pSecond);
}
