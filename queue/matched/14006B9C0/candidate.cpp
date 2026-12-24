// 0x000000014006B9C0  lane 2r-djd1
// Looks up a table record by the unit's table index and an id, then runs the handler for the record's kind (1 to 6)
// on the unit and the given argument; true only when the handler succeeds.
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x08[0x1B5];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_14006B9C0
{
    char pad00[0x35];
    unsigned char nKind;                    // 0x35
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

typedef int (*Handler_14006B9C0)(D2UnitStrc* pUnit, void* pArg);
extern Handler_14006B9C0 const g_0000000141568EC0[];   // 0x0000000141568EC0

// 0x000000014006B9C0
int sub_000000014006B9C0(D2UnitStrc* pUnit, void* pArg, int nValue)
{
    Record_14006B9C0* pRecord = static_cast<Record_14006B9C0*>(((void*)sub_0000000140067390(pUnit ? pUnit->tableIndex : 0, nValue)));
    if (!pRecord)
        return 0;
    unsigned char nKind = pRecord->nKind;
    if (nKind < 1 || nKind > 6)
        return 0;
    Handler_14006B9C0 pfnHandler = g_0000000141568EC0[nKind];
    if (!pfnHandler(pUnit, pArg))
        return 0;
    return 1;
}
