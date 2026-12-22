// Adds an entity with three identity transforms to a component pool, tells the listeners and returns the new value.
#include <float.h>

struct __declspec(align(16)) Float4_140556C20
{
    float x, y, z, w;
};
// An empty box: any point added to it becomes its corners.
struct Box_140556C20
{
    Float4_140556C20 vMin = { FLT_MAX, FLT_MAX, FLT_MAX, 1.0f };        // 0x00
    Float4_140556C20 vMax = { -FLT_MAX, -FLT_MAX, -FLT_MAX, 1.0f };     // 0x10
};
struct Value_140556C20
{
    Box_140556C20 tBox0; Box_140556C20 tBox1; Box_140556C20 tBox2;
    
};
struct Vector_140556C20
{
    Value_140556C20* pBegin;        // 0x00
    Value_140556C20* pEnd;          // 0x08
    Value_140556C20* pCapacity;     // 0x10
};
Value_140556C20* sub_00000001405B6BE0(Vector_140556C20* pVector, Value_140556C20* pWhere, const Value_140556C20* pValue);   // 0x00000001405B6BE0
#include <new>

struct Delegate_140556C20
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                       // 0x08
};
struct Pool_140556C20
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140556C20 tValues;           // 0x38
    Delegate_140556C20* pBegin;         // 0x50
    Delegate_140556C20* pEnd;           // 0x58
};
void sub_00000001405394F0(Pool_140556C20* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert the other unit declared on its notifier view; this unit sees the whole pool

inline void PushBack(Vector_140556C20* pVector, const Value_140556C20& tValue)
{
    if (pVector->pEnd != pVector->pCapacity)
    {
        *pVector->pEnd = Value_140556C20();
        ++pVector->pEnd;
    }
    else
        sub_00000001405B6BE0(pVector, pVector->pEnd, &tValue);
}

// 0x0000000140556C20
Value_140556C20* sub_0000000140556C20(Pool_140556C20* pPool, void* pRegistry, unsigned int nEntity)
{
    Value_140556C20 tValue;
    PushBack(&pPool->tValues, tValue);
    
    sub_00000001405394F0(pPool, nEntity);
    Delegate_140556C20* pEnd = pPool->pEnd;
    for (Delegate_140556C20* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &pPool->tValues.pBegin[pPool->ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
