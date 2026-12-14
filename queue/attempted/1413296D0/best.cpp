struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A growable buffer; a negative capacity means the storage is not owned.
struct Buffer_1413296D0
{
    void* pData;
    long long nSize;
    long long nCapacity;

    Buffer_1413296D0();
    ~Buffer_1413296D0()
    {
        if (nCapacity >= 0)
        {
            sub_0000000140BB4BD0()->Free(pData);
            pData = nullptr;
        }
    }
};

Buffer_1413296D0::Buffer_1413296D0()
{
    pData = nullptr;
    nSize = 0;
    nCapacity = 0;
    sub_0000000140BB4BD0();
}

// Returns a function-local static buffer, built on first use.
// 0x00000001413296D0
Buffer_1413296D0* sub_00000001413296D0()
{
    static Buffer_1413296D0 s_tBuffer;
    return &s_tBuffer;
}
