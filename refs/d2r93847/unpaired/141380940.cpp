// Forwards (pFirst, pSecond) to 0x1413C0430 for the member at +0x50D088 of 0x14139DC70's record. Written from the
// disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413C0430(void* pMember, void* pFirst, void* pSecond);   // 0x00000001413C0430

// 0x0000000141380940
void sub_0000000141380940(void* pFirst, void* pSecond)
{
    sub_00000001413C0430(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x50D088, pFirst, pSecond);
}
