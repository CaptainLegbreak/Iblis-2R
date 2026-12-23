// Destroys the array's elements, wherever they live (inline after the header, or on the heap when the top bit is set), then frees the array.
struct Array_00000001407FD010
{
    unsigned int nHeader;   // count, top bit set when the elements are on the heap
    void* pHeap;   // 0x08

    void* Data()
    {
        return (int)nHeader < 0 ? pHeap : (void*)(((unsigned long long)this + 0xF) & ~7ull);
    }
};

struct Slot_1407EE620;
void sub_00000001407EE620(Slot_1407EE620* pSlots, int nFirst, int nLast);   // 0x00000001407EE620
void sub_00000001407ECC80(Array_00000001407FD010* pArray);   // 0x00000001407ECC80

// 0x00000001407FD010
void sub_00000001407FD010(Array_00000001407FD010* pThis)
{
    if (pThis->Data())
    {
        unsigned int nCount = pThis->nHeader & 0x7FFFFFFF;
        sub_00000001407EE620((Slot_1407EE620*)(pThis->Data()), 0, nCount);
    }
    sub_00000001407ECC80(pThis);
}
