// Passes the block 0x14139DC70 returns and the int argument to 0x14139E560 (tail call).

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014139E560(sub_000000014139DC70_Record* pRecord, int nValue);   // 0x000000014139E560

// 0x00000001413800C0
void sub_00000001413800C0(int nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_000000014139E560(pRecord, nValue);
}
