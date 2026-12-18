// Forwards (pArg, bFlag) to 0x141393A60 for the member at +0x50D468 of 0x14139DC70's record. Written from the disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_0000000141393A60(void* pMember, void* pArg, bool bFlag);   // 0x0000000141393A60

// 0x0000000141380AA0
void sub_0000000141380AA0(void* pArg, bool bFlag)
{
    sub_0000000141393A60(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x50D468, pArg, bFlag);
}
