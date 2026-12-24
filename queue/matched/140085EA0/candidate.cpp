struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_140085EA0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_140085EA0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void Member_14006EFD0(char* pThis);   // 0x0000000140077120
// iblis: differs only the object is passed here; other units guess three more parameters

// An entry member with its own out-of-line destructor.
struct Member140077120_140085EA0
{
    unsigned long long nFirst;

    ~Member140077120_140085EA0()
    {
        Member_14006EFD0((char*)this);
    }
};

// One element.
struct Element_140085EA0
{
    char aPad00[0x8];
    Buffer_140085EA0 tBuffer08;   // 0x8
    char aPad20[0x18];
    Member140077120_140085EA0 tMember38;   // 0x38
    char aPad40[0x18];
    Member140077120_140085EA0 tMember58;   // 0x58
    char aPad60[0x18];
    Member140077120_140085EA0 tMember78;   // 0x78
    char aPad80[0x18];
    Member140077120_140085EA0 tMember98;   // 0x98
    char aPadA0[0x20];
    Member140077120_140085EA0 tMemberC0;   // 0xC0
    char aPadC8[0x18];
    Member140077120_140085EA0 tMemberE0;   // 0xE0
    char aPadE8[0x20];
};

// Destroys every element in [pFirst, pLast).
// 0x0000000140085EA0
void sub_0000000140085EA0(Element_140085EA0* pFirst, Element_140085EA0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->~Element_140085EA0();
    }
}
