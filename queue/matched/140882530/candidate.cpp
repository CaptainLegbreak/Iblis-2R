struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140882530
{
    void* pData;                     // 0x00
    unsigned long long nSize;        // 0x08
    long long nCapacity;             // 0x10: negative while the data is not owned
    char aUnk18[0x18];

    ~Buffer_140882530()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Entry_140882530
{
    Buffer_140882530 tFirst;         // 0x00
    Buffer_140882530 tSecond;        // 0x30
};

// Destroys a range of 0x60-byte entries, each holding two owned buffers.
// 0x0000000140882530
void sub_0000000140882530(Entry_140882530* pFirst, Entry_140882530* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Entry_140882530();
}
