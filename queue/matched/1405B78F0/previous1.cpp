#include "D2R/Allocator.h"

struct IAllocator_14053D7B0 : IAllocator {};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Vector_1401B2760;
void sub_00000001401B2760(Vector_1401B2760* pVector);   // 0x00000001401B2760

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_1405B78F0
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_1405B78F0()
    {
        void* pStorage = pBegin;
        if (pStorage)
        {
            sub_00000001406DC3E0()->Free(pStorage);
            pBegin = nullptr;
            pEnd = nullptr;
            pCapacity = nullptr;
        }
    }
};

struct Vector_00000001405BAB00
{
    void* aData[3];

    void Tidy();   // 0x00000001405BAB00
    ~Vector_00000001405BAB00() { Tidy(); }
};

struct SparseVector_1405B78F0
{
    void* aData[3];
    ~SparseVector_1405B78F0() { sub_00000001401B2760(reinterpret_cast<Vector_1401B2760*>(this)); }
};

// An EnTT storage: its sparse pages, packed entities, then the component arrays.
struct Storage_1405B78F0
{
    void* pUnknown00;                       // 0x00
    SparseVector_1405B78F0 tSparse;              // 0x08
    PlainVector_1405B78F0 tPacked;               // 0x20
    Vector_00000001405BAB00 tDense;                // 0x38
    PlainVector_1405B78F0 tFirst;                // 0x50
    PlainVector_1405B78F0 tSecond;               // 0x68
    PlainVector_1405B78F0 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x00000001405B78F0
Storage_1405B78F0* sub_00000001405B78F0(Storage_1405B78F0* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_1405B78F0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

