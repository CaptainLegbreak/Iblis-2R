struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// One 0x818-byte element of the global table: it starts with a buffer of its own.
struct sub_000000014008B200_Element
{
    void* pData;                            // 0x00
    void* pUnk08;                           // 0x08
    long long nCapacity;                    // 0x10
    char aUnknown18[0x818 - 0x18];
};

void sub_000000014008B200(sub_000000014008B200_Element* pBegin, sub_000000014008B200_Element* pEnd);   // 0x000000014008B200

// The global table: elements, count, capacity (negative when the memory isn't owned).
struct Table_1415ADA70
{
    sub_000000014008B200_Element* pElements;       // 0x00
    unsigned long long nCount;          // 0x08
    long long nCapacity;                // 0x10
};

// A global buffer: data, size, capacity (negative when the memory isn't owned).
struct Buffer_1415ADA70
{
    void* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

struct Head_1415ADA70;
void sub_000000014008A9C0(Head_1415ADA70* pHead);   // 0x000000014008A9C0

extern Table_1415ADA70 g_0000000141F724B0;   // 0x0000000141F724B0
extern Buffer_1415ADA70 g_0000000141F71C98;   // 0x0000000141F71C98
extern Head_1415ADA70 g_0000000141F71C70;   // 0x0000000141F71C70

// Tears down the global table at exit: destroys its elements, frees its memory and the buffer's, then the head object.
// 0x00000001415ADA70
void sub_00000001415ADA70()
{
    sub_000000014008B200(g_0000000141F724B0.pElements, g_0000000141F724B0.pElements + g_0000000141F724B0.nCount);
    if (g_0000000141F724B0.nCapacity >= 0)
    {
        void* p = g_0000000141F724B0.pElements;
        sub_0000000140BB4BD0()->Free(p);
        g_0000000141F724B0.pElements = 0;
    }
    if (g_0000000141F71C98.nCapacity >= 0)
    {
        void* p = g_0000000141F71C98.pData;
        sub_0000000140BB4BD0()->Free(p);
        g_0000000141F71C98.pData = 0;
    }
    sub_000000014008A9C0(&g_0000000141F71C70);
}
