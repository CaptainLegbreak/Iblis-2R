#include <cstdint>

struct Record_1402019A0
{
    char pad000[0x1C4];         // 0x000
    int nValue;                 // 0x1C4
};

struct Object_1402019A0
{
    char pad000[0x1BD];         // 0x000
    unsigned char nType;        // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
void sub_00000001401BCBA0(Object_1402019A0* pObject, int nValue);   // 0x00000001401BCBA0

// Applies the record's value (or 0 when there is no record) to the object.
// 0x00000001402019A0
int sub_00000001402019A0(Object_1402019A0* pObject, int nId)
{
    const Record_1402019A0* pRecord = (const Record_1402019A0*)((void*)sub_000000014006CD90(pObject ? pObject->nType : 0, nId));
    if (pRecord == nullptr)
        sub_00000001401BCBA0(pObject, 0);
    else
        sub_00000001401BCBA0(pObject, pRecord->nValue);
    return 1;
}
