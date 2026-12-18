// Forwards (pArg, bFlag) to 0x1413BE490 for the member at +0x50D060 of 0x14139DC70's record. Written from the disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413BE490(void* pMember, void* pArg, bool bFlag);   // 0x00000001413BE490

// 0x0000000141428ED0
void sub_0000000141428ED0(void* pArg, bool bFlag)
{
    sub_00000001413BE490(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x50D060, pArg, bFlag);
}
