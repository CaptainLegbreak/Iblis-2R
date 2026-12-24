struct D2UnknownEntryStrc
{
    long long nData[2];                     // 0x00
};

struct D2UnknownStrc
{
    char unk0x000[0x38];
    D2UnknownEntryStrc* pEntries;           // 0x38
    D2UnknownEntryStrc* pTop;               // 0x40
};

// 0x00000001404CA890
void sub_00000001404CA890(D2UnknownStrc* pThis, long long nIndex)
{
    D2UnknownEntryStrc tLast = pThis->pTop[-1];
    pThis->pEntries[nIndex] = tLast;
    --pThis->pTop;
}
