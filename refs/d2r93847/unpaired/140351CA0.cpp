// The int at +0x0C of the record 0x1402EF120 returns, 0 when there is none.

struct sub_00000001402EF120_Record
{
    char _unk0x00[0x0C];
    int nField0C;                                    // +0x0C
};

sub_00000001402EF120_Record* sub_00000001402EF120(void* pObject);   // 0x00000001402EF120

// 0x0000000140351CA0
int sub_0000000140351CA0(void* pObject)
{
    sub_00000001402EF120_Record* pRecord = sub_00000001402EF120(pObject);
    if (!pRecord)
    {
        return 0;
    }
    return pRecord->nField0C;
}
