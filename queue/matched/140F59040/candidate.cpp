struct D2RecordStrc
{
    char pad0x00[0x58];
    int nType;                              // 0x58
};

// 0 when the record's type is 0x1A, otherwise 2.
// 0x0000000140F59040
int sub_0000000140F59040(D2RecordStrc* pRecord)
{
    return pRecord->nType == 0x1A ? 0 : 2;
}
