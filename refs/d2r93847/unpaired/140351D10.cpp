// The int at +0x2C of the record 0x1402EF120 returns.

struct sub_00000001402EF120_Record
{
    char _unk0x00[0x2C];
    int nField2C;                                    // +0x2C
};

sub_00000001402EF120_Record* sub_00000001402EF120(void* pObject);   // 0x00000001402EF120

// 0x0000000140351D10
int sub_0000000140351D10(void* pObject)
{
    return sub_00000001402EF120(pObject)->nField2C;
}
