// Reports whether the lookup keyed by the object's type byte finds an entry for the given id.

#include <cstdint>

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

struct Object
{
    unsigned char pad0[0x106];
    unsigned char nType;
};

// 0x000000014041FB50
int sub_000000014041FB50(Object* pObject, int nUnused, int nId)
{
    return ((void*)sub_0000000140067390(pObject->nType, nId)) != nullptr;
}
