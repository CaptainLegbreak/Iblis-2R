// The int at +0x1530 of the data set's data tables.

struct D2DataTables
{
    char _unk0x0000[0x1530];
    int nField1530;                                  // +0x1530
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

// 0x000000014038FC70
int sub_000000014038FC70(unsigned char nDataSet)
{
    return DATATBLS_GetDataTables(nDataSet)->nField1530;
}
