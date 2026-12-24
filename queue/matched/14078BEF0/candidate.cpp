// Destroys the array's elements, wherever they live (inline after the header, or on the heap when the top bit is set), then frees the array.
struct Array_000000014078BEF0
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_14077D500;
void sub_000000014077D500(Slot_14077D500* pSlots, int nFirst, int nLast);   // 0x000000014077D500
void sub_000000014077BB60(Array_000000014078BEF0* pArray);   // 0x000000014077BB60

// 0x000000014078BEF0
void sub_000000014078BEF0(Array_000000014078BEF0* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_000000014077D500((Slot_14077D500*)(pThis->Data()), 0, nCount);
    }
    sub_000000014077BB60(pThis);
}
