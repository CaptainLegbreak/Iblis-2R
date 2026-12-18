// Forwarder: calls 0x14139DCF0 on the record 0x14139DC70 returns with the object and the byte argument. Written
// from the disassembly.

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014139DCF0(sub_000000014139DC70_Record* pRecord, void* pObject, unsigned char nValue);   // 0x000000014139DCF0

// 0x000000014137D180
void sub_000000014137D180(void* pObject, unsigned char nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_000000014139DCF0(pRecord, pObject, nValue);
}
