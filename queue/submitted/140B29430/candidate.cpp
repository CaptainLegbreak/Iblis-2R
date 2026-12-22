// iblis: eh:sc
// A buffer's destructor: frees the storage through the allocator when it owns memory (capacity non-negative).
// Destructors are noexcept, so under /EH it gets a frame that terminates if Free throws; the allocator getter is
// known not to throw (LTCG), which is why the frame starts at the virtual call.

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0

struct Buffer_140B29430
{
    void* p00;
    void* pData;
    long long nSize;
    long long nCapacity;
    ~Buffer_140B29430();
};

// 0x0000000140B29430
Buffer_140B29430::~Buffer_140B29430()
{
    if (nCapacity >= 0)
    {
        void* pMemory = pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
