typedef unsigned char uint8_t;
typedef unsigned int uint32_t;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    char _unk0x08[0x124];
    int dwOwnerGUID;                        // 0x12C
    char _unk0x130[0x8D];
    unsigned char tableIndex;               // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_00000001401B4790(D2UnitStrc* pUnit, int nValue); // 0x00000001401B4790
int sub_0000000140180A70(D2UnitStrc* pUnit, int* pFirst, int* pSecond); // 0x0000000140180A70
D2UnitStrc* sub_0000000140180C50(D2UnitStrc* pUnit, int nResult, int nValue, int nParam, int nUnk);   // 0x0000000140180C50

static inline int GetOwnerGUID(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

// 0x00000001401B6420
int sub_00000001401B6420(D2UnitStrc* pUnit, int nValue, int nParam)
{
    if (!((void*)sub_0000000140067390(pUnit ? pUnit->tableIndex : 0, nValue)))
        return 0;
    int nResult = sub_00000001401B4790(pUnit, nValue);
    if (nResult < 0)
        return 0;
    int nFirst, nSecond;
    if (!sub_0000000140180A70(pUnit, &nFirst, &nSecond))
        return 0;
    sub_0000000140180C50(pUnit, nResult, nValue, nParam, GetOwnerGUID(pUnit));
    return 1;
}
