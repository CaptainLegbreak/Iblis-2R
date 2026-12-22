// 0x00000001400754D0  lane 2r-djd1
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

struct Record_1400754D0
{
    char pad00[0x35];
    unsigned char nKind;                    // 0x35
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

typedef int (*Handler_1400754D0)(D2UnitStrc* pUnit, void* pArg);
extern Handler_1400754D0 const g_00000001415FED30[];   // 0x00000001415FED30

// 0x00000001400754D0
int sub_00000001400754D0(D2UnitStrc* pUnit, void* pArg, int nValue)
{
    Record_1400754D0* pRecord = static_cast<Record_1400754D0*>(((void*)sub_000000014006CD90(pUnit ? pUnit->tableIndex : 0, nValue)));
    if (!pRecord)
        return 0;
    unsigned char nKind = pRecord->nKind;
    if (nKind < 1 || nKind > 6)
        return 0;
    Handler_1400754D0 pfnHandler = g_00000001415FED30[nKind];
    if (!pfnHandler(pUnit, pArg))
        return 0;
    return 1;
}
