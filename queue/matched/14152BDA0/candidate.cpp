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

extern Array_000000014078BEF0 g_0000000141D3BC40;   // 0x0000000141D3BC40

// Destroys the global array at exit.
// 0x000000014152BDA0
void sub_000000014152BDA0()
{
    if (g_0000000141D3BC40.Data())
    {
        unsigned int nCount = g_0000000141D3BC40.nHeader & 0x7FFFFFFF;
        sub_000000014077D500((Slot_14077D500*)(g_0000000141D3BC40.Data()), 0, nCount);
    }
    sub_000000014077BB60(&g_0000000141D3BC40);
}
