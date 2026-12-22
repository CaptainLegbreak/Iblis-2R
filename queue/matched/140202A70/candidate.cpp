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
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
int sub_0000000140200DF0(D2UnitStrc* pUnit, int nValue); // 0x0000000140200DF0
int sub_00000001401B7730(D2UnitStrc* pUnit, int* pFirst, int* pSecond); // 0x00000001401B7730
D2UnitStrc* sub_00000001401B7910(D2UnitStrc* pUnit, int nResult, int nValue, int nParam, int nUnk);   // 0x00000001401B7910

static inline int GetOwnerGUID(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->dwOwnerGUID;
}

// 0x0000000140202A70
int sub_0000000140202A70(D2UnitStrc* pUnit, int nValue, int nParam)
{
    if (!((void*)sub_000000014006CD90(pUnit ? pUnit->tableIndex : 0, nValue)))
        return 0;
    int nResult = sub_0000000140200DF0(pUnit, nValue);
    if (nResult < 0)
        return 0;
    int nFirst, nSecond;
    if (!sub_00000001401B7730(pUnit, &nFirst, &nSecond))
        return 0;
    sub_00000001401B7910(pUnit, nResult, nValue, nParam, GetOwnerGUID(pUnit));
    return 1;
}
