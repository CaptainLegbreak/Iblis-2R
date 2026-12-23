#include "D2R/Allocator.h"

struct IAllocator_14053D7B0 : IAllocator {};
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Vector_1401B2760;
void sub_00000001401B2760(Vector_1401B2760* pVector);   // 0x00000001401B2760

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_140598860
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_140598860()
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

struct Vector_000000014059C930
{
    void* aData[3];

    void Tidy();   // 0x000000014059C930
    ~Vector_000000014059C930() { Tidy(); }
};

struct SparseVector_140598860
{
    void* aData[3];
    ~SparseVector_140598860() { sub_00000001401B2760(reinterpret_cast<Vector_1401B2760*>(this)); }
};

// An EnTT storage: its sparse pages, packed entities, then the component arrays.
struct Storage_140598860
{
    void* pUnknown00;                       // 0x00
    SparseVector_140598860 tSparse;              // 0x08
    PlainVector_140598860 tPacked;               // 0x20
    Vector_000000014059C930 tDense;                // 0x38
    PlainVector_140598860 tFirst;                // 0x50
    PlainVector_140598860 tSecond;               // 0x68
    PlainVector_140598860 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x0000000140598860
Storage_140598860* sub_0000000140598860(Storage_140598860* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_140598860();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

