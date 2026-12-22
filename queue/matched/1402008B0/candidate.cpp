typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x08[0x1B5];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
int sub_0000000140200DF0(D2UnitStrc* pUnit, int nValue); // 0x0000000140200DF0
int sub_00000001401BCA80(D2UnitStrc* pUnit, int nValue); // 0x00000001401BCA80

// 0x00000001402008B0
int sub_00000001402008B0(D2UnitStrc* pUnit, int nValue)
{
    if (!((void*)sub_000000014006CD90(pUnit ? pUnit->tableIndex : 0, nValue)))
        return 0;
    int nResult = sub_0000000140200DF0(pUnit, nValue);
    if (nResult <= 0)
        return 0;
    if (!sub_00000001401BCA80(pUnit, nResult))
        return 0;
    return 1;
}
