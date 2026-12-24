// 0.0
// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
enum class Entity : unsigned int {};
using SparseSet = entt::basic_sparse_set<Entity>;
template <int nSize>
struct Component
{
    char aData[nSize];
};
template <int nSize>
using Pool = entt::basic_storage<Entity, Component<nSize>>;
template <int nSize>
inline void* Get(void* pPool, Entity nEntity)
{
    return &((Pool<nSize>*)pPool)->get(nEntity);
}
template <int nSize>
inline void* TryGet(void* pPool, Entity nEntity)
{
    return ((Pool<nSize>*)pPool)->contains(nEntity) ? &((Pool<nSize>*)pPool)->get(nEntity) : nullptr;
}
struct Pool_1405219A0;
struct Registry_1405219A0
{
    Pool_1405219A0& Assure();   // 0x00000001405219A0
};

// Lifted from the image's own code with Ghidra's decompiler, its shape then found by search: names and types are inferred.
// 0x0000000140504CD0
void sub_0000000140504CD0(long long nArg1, long long *pArg2, void **pArg3, int nArg4, int nArg5)
{
    unsigned int *pValue1;
    unsigned int nValue1;
    void* pValue2;
    long long pValue3;
    unsigned long long nValue2;
    unsigned int *pValue4;

    pValue3 = *pArg2;
    if (pValue3 != 0)
    {
        pValue4 = *(unsigned int **)(pValue3 + 0x10);
        pValue1 = pValue4 + *(long long *)(pValue3 + 0x18);
        for (; pValue4 != pValue1; pValue4 = pValue4 + 1)
        {
            nValue1 = *pValue4;
            pValue2 = (&((Registry_1405219A0*)(*pArg3))->Assure());
            nValue2 = (unsigned long long)((nValue1 >> 8) & 0xfff);
            pValue3 = (long long)(TryGet<0x20>((void *)((long long)pValue2), (Entity)nValue1));
            if (pValue3 != 0)
            {
                *(char *)(pValue3 + 0x18) = nArg4;
                *(char *)(pValue3 + 0x19) = nArg5;
            }
        }
    }
}
