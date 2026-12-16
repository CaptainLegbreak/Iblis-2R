struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1408F3960
{
    void* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    long long nCapacity;             // 0x10: negative while the data is not owned
    char aUnk18[0x18];

    ~Buffer_1408F3960()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Entry_1408F3960
{
    Buffer_1408F3960 tFirst;         // 0x00
    Buffer_1408F3960 tSecond;        // 0x30
};

// Destroys a range of 0x60-byte entries, each holding two owned buffers.
// 0x00000001408F3960
void sub_00000001408F3960(Entry_1408F3960* pFirst, Entry_1408F3960* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_1408F3960();
}
