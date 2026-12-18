// Forwards (pFirst, pSecond) to 0x14138A280 for the member at +0x510300 of 0x14139DC70's record. Written from the
// disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014138A280(void* pMember, void* pFirst, void* pSecond);   // 0x000000014138A280

// 0x000000014137F410
void sub_000000014137F410(void* pFirst, void* pSecond)
{
    sub_000000014138A280(reinterpret_cast<unsigned char*>(sub_000000014139DC70()) + 0x510300, pFirst, pSecond);
}
