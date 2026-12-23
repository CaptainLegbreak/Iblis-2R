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

extern Array_00000001407FD010 g_0000000141E2AEF0;   // 0x0000000141E2AEF0

// Destroys the global array at exit.
// 0x00000001415BA540
void sub_00000001415BA540()
{
    if (g_0000000141E2AEF0.Data())
    {
        unsigned int nCount = g_0000000141E2AEF0.nHeader & 0x7FFFFFFF;
        sub_00000001407EE620((Slot_1407EE620*)(g_0000000141E2AEF0.Data()), 0, nCount);
    }
    sub_00000001407ECC80(&g_0000000141E2AEF0);
}
