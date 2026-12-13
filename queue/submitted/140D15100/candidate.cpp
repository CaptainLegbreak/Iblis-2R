struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

inline void ReleaseBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        buffer.pData = nullptr;
    }
}

inline void FreeBuffer(Buffer& buffer)
{
    if (buffer.nCapacity >= 0)
    {
        void* pMemory = buffer.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}


struct Owner_140D15100
{
    Buffer tFirst;    // +0x00
    char pad18[0x10];
    Buffer tSecond;   // +0x28

    void Clear();
};

// 0x0000000140D15100
void Owner_140D15100::Clear()
{
    ReleaseBuffer(tSecond);
    FreeBuffer(tFirst);
}
