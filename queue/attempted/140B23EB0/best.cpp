// Destructor: sets the class's vtable, then destroys its three arrays in reverse order, freeing each one's storage
// through the engine allocator when it owns it; the last array also clears its pointer.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_0000000140B23EB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Buffer_0000000140B23EB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Array_0000000140B23EB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Array_0000000140B23EB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = 0;
        }
    }
};

extern const char g_0000000141776A88[];   // 0x0000000141776A88

struct Object_0000000140B23EB0
{
    const void* pVtbl;                      // 0x00
    Buffer_0000000140B23EB0 tFirst;         // 0x08
    char a20[0x10];
    Buffer_0000000140B23EB0 tSecond;        // 0x30
    char a48[0x28];
    Array_0000000140B23EB0 tThird;          // 0x70

    ~Object_0000000140B23EB0();
};

// 0x0000000140B23EB0
Object_0000000140B23EB0::~Object_0000000140B23EB0()
{
    pVtbl = g_0000000141776A88;
}
