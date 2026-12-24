struct D2Record140B65730Strc
{
    void* pValue;                       // 0x00
};

// Stores argument 2 in the record and returns the record.
// 0x000000014074CAE0
D2Record140B65730Strc* sub_000000014074CAE0(D2Record140B65730Strc* pRecord, void* pValue)
{
    pRecord->pValue = pValue;
    return pRecord;
}
