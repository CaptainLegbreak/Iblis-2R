struct D2RecordStrc
{
    char pad0x000[0x58];
    int nType;                              // 0x58
    char pad0x05C[0xA4];
    int nState;                             // 0x100
};

// 0 when the record's type is 0x21 and its state is not 1 to 3, otherwise 2.
// 0x0000000140F58F70
int sub_0000000140F58F70(D2RecordStrc* pRecord)
{
    if ((unsigned int)(pRecord->nState - 1) > 2 && pRecord->nType == 0x21)
        return 0;
    return 2;
}
