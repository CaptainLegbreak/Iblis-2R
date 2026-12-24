#include <cstdint>

struct Object_1401B5340
{
    char unk0x000[0x1BD];
    unsigned char nType;                    // 0x1BD
};

struct Record_14018D3F0
{
    char unk0x000[0x16C];
    int nValue;                             // 0x16C
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nValue, int nId, int nArg);   // 0x000000014028D240
void sub_00000001401857E0(Object_1401B5340* pUnit, int nValue);   // 0x00000001401857E0

// Looks up record nId of the unit's data version (version 0 without a unit), passes its value at 0x16C, the
// id and nArg to 0x14028D240, and hands the result to 0x1401857E0. Returns 0 when there is no record, 1 otherwise.
// 0x000000014018D3F0
int sub_000000014018D3F0(Object_1401B5340* pUnit, int nId, int nArg)
{
    unsigned char nVersion = !pUnit ? 0 : pUnit->nType;
    Record_14018D3F0* pRecord = (Record_14018D3F0*)((void*)sub_0000000140067390(nVersion, nId));
    if (!pRecord)
        return 0;
    sub_00000001401857E0(pUnit, sub_000000014028D240(nVersion, pUnit, pRecord->nValue, nId, nArg));
    return 1;
}
