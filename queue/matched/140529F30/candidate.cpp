#include "D2R/Allocator.h"

struct Registry_14066C7B0 : IAllocator {};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Vector_140174E10;
void sub_0000000140174E10(Vector_140174E10* pVector);   // 0x0000000140174E10

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_140529F30
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_140529F30()
    {
        void* pStorage = pBegin;
        if (pStorage)
        {
            sub_000000014066C7B0()->Free(pStorage);
            pBegin = nullptr;
            pEnd = nullptr;
            pCapacity = nullptr;
        }
    }
};

struct Vector_000000014052E000
{
    void* aData[3];

    void Tidy();   // 0x000000014052E000
    ~Vector_000000014052E000() { Tidy(); }
};

struct SparseVector_140529F30
{
    void* aData[3];
    ~SparseVector_140529F30() { sub_0000000140174E10(reinterpret_cast<Vector_140174E10*>(this)); }
};

// An EnTT storage: its sparse pages, packed entities, then the component arrays.
struct Storage_140529F30
{
    void* pUnknown00;                       // 0x00
    SparseVector_140529F30 tSparse;              // 0x08
    PlainVector_140529F30 tPacked;               // 0x20
    Vector_000000014052E000 tDense;                // 0x38
    PlainVector_140529F30 tFirst;                // 0x50
    PlainVector_140529F30 tSecond;               // 0x68
    PlainVector_140529F30 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x0000000140529F30
Storage_140529F30* sub_0000000140529F30(Storage_140529F30* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_140529F30();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

