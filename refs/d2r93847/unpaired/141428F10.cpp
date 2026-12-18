// Forwards (pFirst, pSecond) to 0x1413BEBB0 for the member at +0x50D060 of 0x14139DC70's record. Written from the
// disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BEBB0(void* pMember, void* pFirst, void* pSecond);   // 0x00000001413BEBB0

// 0x0000000141428F10
void sub_0000000141428F10(void* pFirst, void* pSecond)
{
    sub_00000001413BEBB0(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x50D060, pFirst, pSecond);
}
