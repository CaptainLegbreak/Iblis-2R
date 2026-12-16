struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1408B7390
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned

    ~Buffer_1408B7390()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1408B7390
{
    Buffer_1408B7390 tFirst;                // 0x000
    char unk0x018[0xA0];                    // 0x018
    Buffer_1408B7390 tSecond;               // 0x0B8
    char unk0x0D0[0xA0];                    // 0x0D0
    Buffer_1408B7390 tThird;                // 0x170
};

// Destroys the object's three owned buffers (0x170, 0xB8, then 0x00).
// 0x00000001408B7390
void sub_00000001408B7390(Object_1408B7390* pObject)
{
    pObject->~Object_1408B7390();
}
