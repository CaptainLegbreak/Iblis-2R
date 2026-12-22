struct Allocator_140B492A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

// Storage whose allocator pointer carries a flag in bit 0 (set: not owned).
struct TaggedBuffer_140B492A0
{
    unsigned long long nAllocator;   // 0x00
    void* pData;                     // 0x08

    ~TaggedBuffer_140B492A0()
    {
        if (!(*reinterpret_cast<const unsigned char*>(&nAllocator) & 1))
            reinterpret_cast<Allocator_140B492A0*>(nAllocator & ~1ull)->Free(pData);
    }
};

struct Buffer_140B492A0
{
    Allocator_140B492A0* pAllocator; // 0x00
    void* pData;                     // 0x08

    ~Buffer_140B492A0() { pAllocator->Free(pData); }
};

struct Entry_140B492A0
{
    TaggedBuffer_140B492A0 t00;      // 0x00
    char aUnk10[0x10];
    TaggedBuffer_140B492A0 t20;      // 0x20
    char aUnk30[0x10];
    TaggedBuffer_140B492A0 t40;      // 0x40
    char aUnk50[0x10];
    TaggedBuffer_140B492A0 t60;      // 0x60
    char aUnk70[0x20];
    Buffer_140B492A0 t90;            // 0x90
    char aUnkA0[8];
};

// Destroys nCount consecutive 0xA8-byte entries.
// 0x0000000140B492A0
void sub_0000000140B492A0(Entry_140B492A0* pEntries, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
        pEntries[i].~Entry_140B492A0();
}
