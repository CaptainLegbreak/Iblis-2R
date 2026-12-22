#include <cstdint>

struct Object_1402019A0
{
    char unk0x000[0x1BD];
    unsigned char nType;                    // 0x1BD
};

struct Record_1401F8DA0
{
    char unk0x000[0x1D8];
    int nValue;                             // 0x1D8
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
void sub_00000001401BCBA0(Object_1402019A0* pUnit, int nValue);   // 0x00000001401BCBA0

inline Record_1401F8DA0* GetRecord_1401F8DA0(unsigned char nVersion, int nId)
{
    return (Record_1401F8DA0*)((void*)sub_000000014006CD90(nVersion, nId));
}

// Looks up record nId of the unit's data version (version 0 without a unit) and, when it exists, hands its
// value at 0x1D8 to 0x1401BCBA0. Returns 0 when there is no record, 1 otherwise.
// 0x00000001401F8DA0
int sub_00000001401F8DA0(Object_1402019A0* pUnit, int nId)
{
    unsigned char nVersion = !pUnit ? 0 : pUnit->nType;
    if (!GetRecord_1401F8DA0(nVersion, nId))
        return 0;
    Record_1401F8DA0* pRecord = GetRecord_1401F8DA0(nVersion, nId);
    sub_00000001401BCBA0(pUnit, !pRecord ? 0 : pRecord->nValue);
    return 1;
}
