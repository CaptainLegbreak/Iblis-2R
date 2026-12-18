// Forwards (nId, bFlag) to 0x1413B3050 for the member at +0x50FE28 of 0x14139DC70's record. Written from the
// disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_00000001413B3050(void* pMember, int nId, bool bFlag);   // 0x00000001413B3050

// 0x000000014137C3D0
void sub_000000014137C3D0(int nId, bool bFlag)
{
    sub_00000001413B3050(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x50FE28, nId, bFlag);
}
