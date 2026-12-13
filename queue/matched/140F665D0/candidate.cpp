struct D2KindTxtStrc
{
    int nUnknown;                           // 0x00
    int nKind;                              // 0x04
    char pad0x08[0x10];
};

struct D2RecordStrc
{
    char pad0x00[0x58];
    int nType;                              // 0x58
};

extern const D2KindTxtStrc g_000000014165AE20[];   // 0x000000014165AE20

// 0 when the record type's kind is 5, otherwise 2.
// 0x0000000140F665D0
int sub_0000000140F665D0(D2RecordStrc* pRecord)
{
    return g_000000014165AE20[pRecord->nType].nKind == 5 ? 0 : 2;
}
