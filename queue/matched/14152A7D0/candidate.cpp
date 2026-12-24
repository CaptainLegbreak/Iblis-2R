struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer whose capacity is negative when it doesn't own its storage.
struct Buffer_14152A7D0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_14152A7D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Element_14152A7D0
{
    void* pUnknown00;                       // 0x00
    Buffer_14152A7D0 tBuffer;                      // 0x08
    char pad20[0x60 - 0x20];
};

// A vector whose capacity's top bit marks storage it doesn't own.
struct Vector_14152A7D0
{
    Element_14152A7D0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

// file-local: the link knew that no pointer reaches it
static Vector_14152A7D0 g_0000000141D39DC0;   // 0x0000000141D39DC0

// Exit-time destructor of a global vector: frees every element's buffer, then the vector's own storage.
// 0x000000014152A7D0
void sub_000000014152A7D0()
{
    Element_14152A7D0* pElement = g_0000000141D39DC0.pData;
    Element_14152A7D0* pEnd = pElement + g_0000000141D39DC0.nSize;
    for (; pElement != pEnd; ++pElement)
        pElement->~Element_14152A7D0();
    if ((g_0000000141D39DC0.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = g_0000000141D39DC0.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        g_0000000141D39DC0.pData = nullptr;
    }
}
