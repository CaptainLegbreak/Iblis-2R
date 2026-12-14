struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C060C0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Buffer_140C060C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_140C060C0
{
    Buffer_140C060C0 tFirst;                // 0x000
    char unk0x018[0x100];                   // 0x018
    Buffer_140C060C0 tSecond;               // 0x118
    char unk0x130[0x100];                   // 0x130
    Buffer_140C060C0 tThird;                // 0x230
};

// Destroys the object's three owned buffers (0x230, 0x118, then 0x00).
// 0x0000000140C060C0
void sub_0000000140C060C0(Object_140C060C0* pObject)
{
    pObject->~Object_140C060C0();
}
