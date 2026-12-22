struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer whose capacity is negative when it doesn't own its storage.
struct Buffer_1415C23F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_1415C23F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Element_1415C23F0
{
    void* pUnknown00;                       // 0x00
    Buffer_1415C23F0 tBuffer;                      // 0x08
    char pad20[0x30 - 0x20];
};

// A vector whose capacity's top bit marks storage it doesn't own.
struct Vector_1415C23F0
{
    Element_1415C23F0* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

static Vector_1415C23F0 g_00000001420BDB88;   // 0x00000001420BDB88
// iblis: differs the same object, seen through the types this unit names

// Exit-time destructor of a global vector: frees every element's buffer, then the vector's own storage.
// 0x00000001415C23F0
void sub_00000001415C23F0()
{
    Element_1415C23F0* pElement = g_00000001420BDB88.pData;
    Element_1415C23F0* pEnd = pElement + g_00000001420BDB88.nSize;
    for (; pElement != pEnd; ++pElement)
        pElement->~Element_1415C23F0();
    if ((g_00000001420BDB88.nCapacity & 0x8000000000000000ULL) == 0)
    {
        void* pMemory = g_00000001420BDB88.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        g_00000001420BDB88.pData = nullptr;
    }
}
