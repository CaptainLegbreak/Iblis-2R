struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Array_1400BDBA0
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    ~Array_1400BDBA0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = nullptr;
        }
    }
};

struct Buffer_1400BDBA0
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned

    ~Buffer_1400BDBA0()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Tables_1400BDBA0
{
    char pad0[0xB40];
    Array_1400BDBA0 tFirst;                 // 0xB40
    char padB58[0xC38 - 0xB58];
    Buffer_1400BDBA0 tSecond;               // 0xC38

    ~Tables_1400BDBA0();
};

// Destructor: frees both arrays' owned storage, the later one first.
// 0x00000001400BDBA0
Tables_1400BDBA0::~Tables_1400BDBA0()
{
}
