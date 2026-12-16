struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_141376520
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    ~Buffer_141376520()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_141376520
{
    char unk0x00[0x08];
    Buffer_141376520 tFirst;            // 0x08
    char unk0x20[0x20];
    Buffer_141376520 tSecond;           // 0x40
    char unk0x58[0x30];
    Buffer_141376520 tThird;            // 0x88
};

// Destroys the object's three buffers in place and returns it.
// 0x0000000141376520
Object_141376520* sub_0000000141376520(Object_141376520* pObject)
{
    pObject->~Object_141376520();
    return pObject;
}
