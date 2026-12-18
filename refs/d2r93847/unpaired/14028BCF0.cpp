struct sub_000000014028BCF0_Record
{
    char _unk0x00[0x8];
    unsigned short wStrings[1];                      // +0x08
};

sub_000000014028BCF0_Record* sub_0000000140088850(void* pArg1, void* pArg2);   // 0x0000000140088850

// 0x000000014028BCF0
unsigned short sub_000000014028BCF0(void* pArg1, void* pArg2, int nIndex)
{
    sub_000000014028BCF0_Record* pRecord = sub_0000000140088850(pArg1, pArg2);
    if (pRecord)
    {
        return pRecord->wStrings[nIndex];
    }

    return 0x1506;
}
