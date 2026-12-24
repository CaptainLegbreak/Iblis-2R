#include <cstdint>

struct Record_1401B5340
{
    char pad000[0x1C4];         // 0x000
    int nValue;                 // 0x1C4
};

struct Object_1401B5340
{
    char pad000[0x1BD];         // 0x000
    unsigned char nType;        // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
void sub_00000001401857E0(Object_1401B5340* pObject, int nValue);   // 0x00000001401857E0

// Applies the record's value (or 0 when there is no record) to the object.
// 0x00000001401B5340
int sub_00000001401B5340(Object_1401B5340* pObject, int nId)
{
    const Record_1401B5340* pRecord = (const Record_1401B5340*)((void*)sub_0000000140067390(pObject ? pObject->nType : 0, nId));
    if (pRecord == nullptr)
        sub_00000001401857E0(pObject, 0);
    else
        sub_00000001401857E0(pObject, pRecord->nValue);
    return 1;
}
