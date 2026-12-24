struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140B8B2D0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Buffer_140B8B2D0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140B8B2D0
{
    Buffer_140B8B2D0 tFirst;                // 0x000
    char unk0x018[0x100];                   // 0x018
    Buffer_140B8B2D0 tSecond;               // 0x118
    char unk0x130[0x100];                   // 0x130
    Buffer_140B8B2D0 tThird;                // 0x230
};

// Destroys the object's three owned buffers (0x230, 0x118, then 0x00).
// 0x0000000140B8B2D0
void sub_0000000140B8B2D0(Object_140B8B2D0* pObject)
{
    pObject->~Object_140B8B2D0();
}
