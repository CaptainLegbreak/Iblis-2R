// The end of the 0x2F0-byte record table at +0x18D8 of the data tables (start plus count at +0x18E0).

struct sub_0000000140332650_Record
{
    char _unk0x000[0x2F0];
};

struct D2DataTables
{
    char _unk0x0000[0x18D8];
    sub_0000000140332650_Record* pRecords;           // +0x18D8
    unsigned long long nRecords;                     // +0x18E0
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

// 0x0000000140332650
sub_0000000140332650_Record* sub_0000000140332650(unsigned char nDataFlag)
{
    D2DataTables* pDataTables = DATATBLS_GetDataTables(nDataFlag);
    return pDataTables->pRecords + pDataTables->nRecords;
}
