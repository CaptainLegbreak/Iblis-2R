inline void* operator new(unsigned long long, void* pWhere) noexcept
{
    return pWhere;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C53180
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    ~Buffer_140C53180()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Block_140C53180
{
    Buffer_140C53180 tBuffer;               // 0x00
    void* aData[8];                         // 0x18

    Block_140C53180(Block_140C53180&& other);   // 0x00000001404D4C60
};

struct Result_140C53180
{
    void* aData[2];

    ~Result_140C53180();
};

struct Optional_140C53180
{
    alignas(8) unsigned char aStorage[sizeof(Block_140C53180)];   // 0x00
    bool bHasValue;                         // 0x58

    Optional_140C53180(Optional_140C53180&& other) : bHasValue(other.bHasValue)
    {
        if (bHasValue)
            new (aStorage) Block_140C53180(static_cast<Block_140C53180&&>(other.Get()));
    }

    Block_140C53180& Get()
    {
        return *reinterpret_cast<Block_140C53180*>(aStorage);
    }

    ~Optional_140C53180()
    {
        if (bHasValue)
            Get().~Block_140C53180();
    }

    Result_140C53180 sub_0000000140C205C0();   // 0x0000000140C205C0
};

// 0x0000000140C53180
Result_140C53180 sub_0000000140C53180(Optional_140C53180&& tSource)
{
    Optional_140C53180 tCopy(static_cast<Optional_140C53180&&>(tSource));
    return tCopy.sub_0000000140C205C0();
}
