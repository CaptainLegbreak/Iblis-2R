struct D2RecordStrc
{
    char pad0x00[0x58];
    int nType;                              // 0x58
};

// 0 when the record's type is 0x19, otherwise 2.
// 0x0000000140F59030
int sub_0000000140F59030(D2RecordStrc* pRecord)
{
    return pRecord->nType == 0x19 ? 0 : 2;
}
