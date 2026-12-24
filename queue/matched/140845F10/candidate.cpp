struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_140845F10
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Buffer_140845F10()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_140845F10
{
    Buffer_140845F10 tFirst;                // 0x000
    char unk0x018[0xA0];                    // 0x018
    Buffer_140845F10 tSecond;               // 0x0B8
    char unk0x0D0[0xA0];                    // 0x0D0
    Buffer_140845F10 tThird;                // 0x170
};

// Destroys the object's three owned buffers (0x170, 0xB8, then 0x00).
// 0x0000000140845F10
void sub_0000000140845F10(Object_140845F10* pObject)
{
    pObject->~Object_140845F10();
}
