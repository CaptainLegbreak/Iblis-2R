// Destroys an array of 0x270-byte entries: each entry's own buffer, then the array's storage.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1402098D0
{
    void* pData;                  // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10  top bit set: storage not owned

    ~Buffer_1402098D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Entry_1402098D0
{
    Buffer_1402098D0 tBuffer;     // 0x00
    char aData[0x258];            // 0x18
};

struct Array_1402098D0
{
    Entry_1402098D0* pData;       // 0x00
    unsigned long long nCount;    // 0x08
    long long nCapacity;          // 0x10  top bit set: storage not owned

    ~Array_1402098D0();
};

// 0x00000001402098D0
Array_1402098D0::~Array_1402098D0()
{
    Entry_1402098D0* pEnd = pData + nCount;
    for (Entry_1402098D0* pEntry = pData; pEntry != pEnd; ++pEntry)
        pEntry->~Entry_1402098D0();
    if (nCapacity >= 0)
    {
        void* pMemory = pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pData = nullptr;
    }
}
