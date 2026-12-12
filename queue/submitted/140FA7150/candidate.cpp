struct D2RecordStrc
{
    char pad0x000[0x1B8];
    int nMode;                              // 0x1B8
    char pad0x1BC[0x40];
    int nState;                             // 0x1FC
};

// 0x0000000140FA7150
int sub_0000000140FA7150(D2RecordStrc* pRecord)
{
    if (pRecord->nMode == 6)
        return pRecord->nState != 2;
    return 2;
}
