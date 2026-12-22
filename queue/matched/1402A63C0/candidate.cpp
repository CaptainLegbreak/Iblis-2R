// iblis: std:c++17
#include <new>
#include <cstring>
struct IAllocator_415AEB00;
struct AllocatorVtbl { void* slot0; void* (*Alloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long); void* slots[2]; void (*Free)(IAllocator_415AEB00*,void*); };
struct IAllocator_415AEB00 { AllocatorVtbl* pVtbl; };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Record {unsigned char bytes[44];};
struct Array { Record* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
void sub_00000001402A5450(Array* self, unsigned long long required);   // 0x00000001402A5450

__forceinline void Erase_1402A63C0(Array* self, Record* pFirst, Record* pLast)
{
    if (pFirst != pLast)
    {
        const unsigned long long nMove = self->data + self->size - pLast;
        memcpy(pFirst, pLast, nMove * sizeof(Record));
        self->size = pFirst + nMove - self->data;
    }
}

__forceinline void Resize_1402A63C0(Array* self, unsigned long long nNewSize)
{
    if (nNewSize < self->size)
    {
        Erase_1402A63C0(self, self->data + nNewSize, self->data + self->size);
        return;
    }
    if (nNewSize <= self->size)
        return;
    sub_00000001402A5450(self, nNewSize);
    for (Record *p = self->data + self->size, *pEnd = self->data + nNewSize; p != pEnd; ++p)
        new (p) Record();
    self->size = nNewSize;
}

struct Holder_1402A63C0
{
    void* p00;
    Array* pArray;      // 0x08
};

// Resizes the held array to the given count and returns its data.
// 0x00000001402A63C0
Record* sub_00000001402A63C0(Holder_1402A63C0* pThis, const unsigned long long* pCount)
{
    Resize_1402A63C0(pThis->pArray, *pCount);
    return pThis->pArray->data;
}
