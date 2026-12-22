#include <cstdint>

struct Object_1402019A0
{
    char unk0x000[0x1BD];
    unsigned char nType;                    // 0x1BD
};

struct Record_1401CF860
{
    char unk0x000[0x16C];
    int nValue;                             // 0x16C
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nValue, int nId, int nArg);   // 0x00000001402C1610
void sub_00000001401BCBA0(Object_1402019A0* pUnit, int nValue);   // 0x00000001401BCBA0

// Looks up record nId of the unit's data version (version 0 without a unit), passes its value at 0x16C, the
// id and nArg to 0x1402C1610, and hands the result to 0x1401BCBA0. Returns 0 when there is no record, 1 otherwise.
// 0x00000001401CF860
int sub_00000001401CF860(Object_1402019A0* pUnit, int nId, int nArg)
{
    unsigned char nVersion = !pUnit ? 0 : pUnit->nType;
    Record_1401CF860* pRecord = (Record_1401CF860*)((void*)sub_000000014006CD90(nVersion, nId));
    if (!pRecord)
        return 0;
    sub_00000001401BCBA0(pUnit, sub_00000001402C1610(nVersion, pUnit, pRecord->nValue, nId, nArg));
    return 1;
}
