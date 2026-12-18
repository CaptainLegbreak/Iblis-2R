// The block at +0x1300 of the data set's data tables.

struct D2DataTablesBlock1300
{
    char _unk0x00[0x08];
};

struct D2DataTables
{
    char _unk0x0000[0x1300];
    D2DataTablesBlock1300 tBlock1300;                // +0x1300
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

// 0x00000001403141A0
D2DataTablesBlock1300* sub_00000001403141A0(unsigned char nDataFlag)
{
    return &DATATBLS_GetDataTables(nDataFlag)->tBlock1300;
}
