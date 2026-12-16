struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_1400964F0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_1400964F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_0000000140085E30(char* pThis);   // 0x0000000140085E30
// iblis: differs only the object is passed here; other units guess three more parameters

// An entry member with its own out-of-line destructor.
struct Member140085E30_1400964F0
{
    unsigned long long nFirst;

    ~Member140085E30_1400964F0()
    {
        sub_0000000140085E30((char*)this);
    }
};

// One element.
struct Element_1400964F0
{
    char aPad00[0x8];
    Buffer_1400964F0 tBuffer08;   // 0x8
    char aPad20[0x18];
    Member140085E30_1400964F0 tMember38;   // 0x38
    char aPad40[0x18];
    Member140085E30_1400964F0 tMember58;   // 0x58
    char aPad60[0x18];
    Member140085E30_1400964F0 tMember78;   // 0x78
    char aPad80[0x18];
    Member140085E30_1400964F0 tMember98;   // 0x98
    char aPadA0[0x20];
    Member140085E30_1400964F0 tMemberC0;   // 0xC0
    char aPadC8[0x18];
    Member140085E30_1400964F0 tMemberE0;   // 0xE0
    char aPadE8[0x20];
};

// Destroys every element in [pFirst, pLast).
// 0x00000001400964F0
void sub_00000001400964F0(Element_1400964F0* pFirst, Element_1400964F0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_1400964F0();
    }
}
