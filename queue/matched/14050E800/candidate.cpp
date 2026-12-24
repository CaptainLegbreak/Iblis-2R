struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A buffer freed through the engine allocator unless the capacity is negative, and cleared after the free.
struct Buffer_14050E800
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10

    ~Buffer_14050E800()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};

struct Object_14050E800
{
    Buffer_14050E800 tFirst;                // 0x000
    char unk0x018[0x088 - 0x018];
    Buffer_14050E800 tSecond;               // 0x088
    char unk0x0A0[0x110 - 0x0A0];
    Buffer_14050E800 tThird;                // 0x110
    char unk0x128[0x198 - 0x128];
    Buffer_14050E800 tFourth;               // 0x198

    ~Object_14050E800();
};

// Destructor: frees the four owned buffers in reverse order.
// 0x000000014050E800
Object_14050E800::~Object_14050E800()
{
}
