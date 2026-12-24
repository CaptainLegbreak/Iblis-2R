#include "D2R/Allocator.h"

struct Registry_14066C7B0 : IAllocator {};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

struct Vector_140174E10;
void sub_0000000140174E10(Vector_140174E10* pVector);   // 0x0000000140174E10

// A vector whose storage comes from the shared allocator; trivially destructible elements.
struct PlainVector_140548E20
{
    void* pBegin;                           // 0x00
    void* pEnd;                             // 0x08
    void* pCapacity;                        // 0x10

    ~PlainVector_140548E20()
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

struct Vector_000000014054C030
{
    void* aData[3];

    void Tidy();   // 0x000000014054C030
    ~Vector_000000014054C030() { Tidy(); }
};

struct SparseVector_140548E20
{
    void* aData[3];
    ~SparseVector_140548E20() { sub_0000000140174E10(reinterpret_cast<Vector_140174E10*>(this)); }
};

// An EnTT storage: its sparse pages, packed entities, then the component arrays.
struct Storage_140548E20
{
    void* pUnknown00;                       // 0x00
    SparseVector_140548E20 tSparse;              // 0x08
    PlainVector_140548E20 tPacked;               // 0x20
    Vector_000000014054C030 tDense;                // 0x38
    PlainVector_140548E20 tFirst;                // 0x50
    PlainVector_140548E20 tSecond;               // 0x68
    PlainVector_140548E20 tThird;                // 0x80
};

// Scalar deleting destructor of the storage (vectors released in reverse order).
// 0x0000000140548E20
Storage_140548E20* sub_0000000140548E20(Storage_140548E20* pStorage, unsigned int nFlags)
{
    pStorage->~Storage_140548E20();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pStorage != nullptr)
            pAllocator->Free(pStorage);
    }
    return pStorage;
}

