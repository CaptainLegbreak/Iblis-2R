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
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_00000001401B4790(D2UnitStrc* pUnit, int nValue); // 0x00000001401B4790
int sub_00000001401856C0(D2UnitStrc* pUnit, int nValue); // 0x00000001401856C0

// 0x00000001401BFBA0
int sub_00000001401BFBA0(D2UnitStrc* pUnit, int nValue)
{
    if (!((void*)sub_0000000140067390(pUnit ? pUnit->tableIndex : 0, nValue)))
        return 0;
    int nResult = sub_00000001401B4790(pUnit, nValue);
    if (nResult <= 0)
        return 0;
    if (!sub_00000001401856C0(pUnit, nResult))
        return 0;
    return 1;
}
