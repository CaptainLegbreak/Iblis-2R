// Destroys an array of 0x270-byte entries: each entry's own buffer, then the array's storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_14024EC40
{
    void* pData;                  // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10  top bit set: storage not owned

    ~Buffer_14024EC40()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Entry_14024EC40
{
    Buffer_14024EC40 tBuffer;     // 0x00
    char aData[0x258];            // 0x18
};

struct Array_14024EC40
{
    Entry_14024EC40* pData;       // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10  top bit set: storage not owned

    ~Array_14024EC40();
};

// 0x000000014024EC40
Array_14024EC40::~Array_14024EC40()
{
    Entry_14024EC40* pEnd = pData + nCount;
    for (Entry_14024EC40* pEntry = pData; pEntry != pEnd; ++pEntry)
        pEntry->~Entry_14024EC40();
    if (nCapacity >= 0)
    {
        void* pMemory = pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pData = nullptr;
    }
}
