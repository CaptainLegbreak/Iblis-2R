struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Array_1400D5330
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    ~Array_1400D5330()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Buffer_1400D5330
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    ~Buffer_1400D5330()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Tables_1400D5330
{
    char pad0[0xB40];
    Array_1400D5330 tFirst;                 // 0xB40
    char padB58[0xC38 - 0xB58];
    Buffer_1400D5330 tSecond;               // 0xC38

    ~Tables_1400D5330();
};

// Destructor: frees both arrays' owned storage, the later one first.
// 0x00000001400D5330
Tables_1400D5330::~Tables_1400D5330()
{
}
