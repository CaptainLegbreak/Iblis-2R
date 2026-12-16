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

struct Holder_0000000140C65AE0
{
    char unk0x00[0x08];
    Buffer tFirst;                    // 0x08
    char unk0x20[0x38 - 0x20];
    Buffer tOptional;                 // 0x38
    char unk0x50[0x60 - 0x50];
    bool bHasOptional;                // 0x60
    char unk0x61[0x68 - 0x61];
    Buffer tLast;                     // 0x68
};

// Frees the holder's buffers, last first; the middle one only when it is set.
// 0x0000000140C65AE0
void sub_0000000140C65AE0(Holder_0000000140C65AE0* pHolder)
{
    FreeBuffer(pHolder->tLast);
    if (pHolder->bHasOptional)
        FreeBuffer(pHolder->tOptional);
    pHolder->bHasOptional = false;
    FreeBuffer(pHolder->tFirst);
}
