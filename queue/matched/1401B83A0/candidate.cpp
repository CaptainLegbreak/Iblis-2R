#include <cstdint>

struct Object_1401B5340
{
    char unk0x000[0x1BD];
    unsigned char nType;                    // 0x1BD
};

struct Record_1401B83A0
{
    char unk0x000[0x1D8];
    int nValue;                             // 0x1D8
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
void sub_00000001401857E0(Object_1401B5340* pUnit, int nValue);   // 0x00000001401857E0

inline Record_1401B83A0* GetRecord_1401B83A0(unsigned char nVersion, int nId)
{
    return (Record_1401B83A0*)((void*)sub_0000000140067390(nVersion, nId));
}

// Looks up record nId of the unit's data version (version 0 without a unit) and, when it exists, hands its
// value at 0x1D8 to 0x1401857E0. Returns 0 when there is no record, 1 otherwise.
// 0x00000001401B83A0
int sub_00000001401B83A0(Object_1401B5340* pUnit, int nId)
{
    unsigned char nVersion = !pUnit ? 0 : pUnit->nType;
    if (!GetRecord_1401B83A0(nVersion, nId))
        return 0;
    Record_1401B83A0* pRecord = GetRecord_1401B83A0(nVersion, nId);
    sub_00000001401857E0(pUnit, !pRecord ? 0 : pRecord->nValue);
    return 1;
}
