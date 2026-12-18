// Forwards (pFirst, pSecond) to 0x1413BB430 for the member at +0x50D230 of 0x14139DC70's record. Written from the
// disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BB430(void* pMember, void* pFirst, void* pSecond);   // 0x00000001413BB430

// 0x000000014137FAA0
void sub_000000014137FAA0(void* pFirst, void* pSecond)
{
    sub_00000001413BB430(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x50D230, pFirst, pSecond);
}
