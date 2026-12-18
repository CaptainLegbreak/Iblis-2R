struct sub_000000014139DC70_Record;

sub_000000014139DC70_Record* sub_000000014139DC70();   // 0x000000014139DC70
void sub_000000014138D0C0(void* pService, int nType, unsigned char nValue);   // 0x000000014138D0C0

// 0x000000014137F980
void sub_000000014137F980(unsigned char nValue)
{
    sub_000000014138D0C0((char*)sub_000000014139DC70() + 0x510300, 0x10, nValue);
}
