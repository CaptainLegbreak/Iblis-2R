struct Allocator_140AB4280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// Storage whose allocator pointer carries a flag in bit 0 (set: not owned).
struct TaggedBuffer_140AB4280
{
    unsigned long long nAllocator;   // 0x00
    void* pData;                     // 0x08

    ~TaggedBuffer_140AB4280()
    {
        if (!(*reinterpret_cast<const unsigned char*>(&nAllocator) & 1))
            reinterpret_cast<Allocator_140AB4280*>(nAllocator & ~1ull)->Free(pData);
    }
};

struct Buffer_140AB4280
{
    Allocator_140AB4280* pAllocator; // 0x00
    void* pData;                     // 0x08

    ~Buffer_140AB4280() { pAllocator->Free(pData); }
};

struct Entry_140AB4280
{
    TaggedBuffer_140AB4280 tFirst;   // 0x00
    char aUnk10[0x38];
    TaggedBuffer_140AB4280 tSecond;  // 0x48
    char aUnk58[0x10];
    Buffer_140AB4280 tThird;         // 0x68
    char aUnk78[8];
};

// Destroys nCount consecutive 0x80-byte entries.
// 0x0000000140AB4280
void sub_0000000140AB4280(Entry_140AB4280* pEntries, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
        pEntries[i].~Entry_140AB4280();
}
