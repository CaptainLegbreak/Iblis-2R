struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// One 0x818-byte element of the global table: it starts with a buffer of its own.
struct sub_000000014007C160_Element
{
    void* pData;                            // 0x00
    void* pUnk08;                           // 0x08
    long long nCapacity;                    // 0x10
    char aUnknown18[0x818 - 0x18];
};

void sub_000000014007C160(sub_000000014007C160_Element* pBegin, sub_000000014007C160_Element* pEnd);   // 0x000000014007C160

// The global table: elements, count, capacity (negative when the memory isn't owned).
struct Table_14151F380
{
    sub_000000014007C160_Element* pElements;       // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};

// A global buffer: data, size, capacity (negative when the memory isn't owned).
struct Buffer_14151F380
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

struct Head_14151F380;
void sub_000000014007B920(Head_14151F380* pHead);   // 0x000000014007B920

extern Table_14151F380 g_0000000141E83210;   // 0x0000000141E83210
extern Buffer_14151F380 g_0000000141E829F8;   // 0x0000000141E829F8
extern Head_14151F380 g_0000000141E829D0;   // 0x0000000141E829D0

// Tears down the global table at exit: destroys its elements, frees its memory and the buffer's, then the head object.
// 0x000000014151F380
void sub_000000014151F380()
{
    sub_000000014007C160(g_0000000141E83210.pElements, g_0000000141E83210.pElements + g_0000000141E83210.nCount);
    if (g_0000000141E83210.nCapacity >= 0)
    {
        void* p = g_0000000141E83210.pElements;
        sub_0000000140B3AC60()->Free(p);
        g_0000000141E83210.pElements = 0;
    }
    if (g_0000000141E829F8.nCapacity >= 0)
    {
        void* p = g_0000000141E829F8.pData;
        sub_0000000140B3AC60()->Free(p);
        g_0000000141E829F8.pData = 0;
    }
    sub_000000014007B920(&g_0000000141E829D0);
}
