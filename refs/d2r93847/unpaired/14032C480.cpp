// The pointer at +0x1468 of the data set's data tables.

struct D2DataTables
{
    char _unk0x0000[0x1468];
    void* pField1468;                                // +0x1468
};

D2DataTables* DATATBLS_GetDataTables(unsigned char nDataFlag);   // 0x0000000140300A90

// 0x000000014032C480
void* sub_000000014032C480(unsigned char nDataFlag)
{
    return DATATBLS_GetDataTables(nDataFlag)->pField1468;
}
