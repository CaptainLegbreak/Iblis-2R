// Passes the block 0x14139DC70 returns and the int argument to 0x14139E5C0 (tail call).

struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014139E5C0(sub_000000014139DC70_Record* pRecord, int nValue);   // 0x000000014139E5C0

// 0x0000000141380140
void sub_0000000141380140(int nValue)
{
    sub_000000014139DC70_Record* pRecord = sub_000000014139DC70();
    sub_000000014139E5C0(pRecord, nValue);
}
