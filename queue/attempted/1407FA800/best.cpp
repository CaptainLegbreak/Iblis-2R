#include <intrin.h>
void sub_00000001407E7E40(void* dest, const void* source, long long length); // 0x00000001407E7E40

struct Ref_1407FA800 { virtual void Slot0(); virtual void Destroy(); volatile long count; };
struct Entry_1407FA800 { Ref_1407FA800* object; void* value; };

// Small vector of 16-byte entries: the top bit of the first word says the entries live on the heap (pointer at +8),
// otherwise they are stored inline right after the header.
struct SmallArray_1407FA800
{
    unsigned int bits;          // 0x00: size, bit 31 = heap
    unsigned int pad;
    Entry_1407FA800* heap;      // 0x08

    Entry_1407FA800* Data() { return (int)bits < 0 ? heap : (Entry_1407FA800*)((unsigned long long)((char*)this + 0xF) & ~7ull); }
    unsigned int Size() const { return bits & 0x7FFFFFFF; }
    void Erase(unsigned first, unsigned last);
};

// Inferred: erases entries [first, last) (releasing their references) and moves the tail down.
// 0x00000001407FA800
void SmallArray_1407FA800::Erase(unsigned first, unsigned last)
{
    auto self = this;
    auto end = self->Data() + last;
    for (long long i = (int)(first - last); i < 0; ++i)
    {
        auto object = end[i].object;
        if (object && _InterlockedExchangeAdd(&object->count, -1) == 1)
            object->Destroy();
    }
    int tail = self->Size() - last;
    if (tail)
    {
        auto source = self->Data() + last;
        sub_00000001407E7E40(self->Data() + first, source, (unsigned long long)(unsigned)tail * 16);
    }
    self->bits = (tail + first) | (self->bits & 0x80000000);
}
