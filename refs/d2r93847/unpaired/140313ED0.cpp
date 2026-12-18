// The block at +0x16B8 of the data set's data tables.

struct D2DataTablesBlock16B8
{
    char _unk0x00[0x08];
};

struct D2DataTables
{
    char _unk0x0000[0x16B8];
    D2DataTablesBlock16B8 tBlock16B8;                // +0x16B8
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

// 0x0000000140313ED0
D2DataTablesBlock16B8* sub_0000000140313ED0(unsigned char nDataFlag)
{
    return &DATATBLS_GetDataTables(nDataFlag)->tBlock16B8;
}
