// Forwarder: calls 0x14139EA00 on the record 0x14139DC70 returns with the two arguments. Written from the disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014139EA00(sub_000000014139DC70_Record* pRecord, void* pFirst, void* pSecond);   // 0x000000014139EA00

// 0x000000014137DD80
void sub_000000014137DD80(void* pFirst, void* pSecond)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_000000014139EA00(pRecord, pFirst, pSecond);
}
