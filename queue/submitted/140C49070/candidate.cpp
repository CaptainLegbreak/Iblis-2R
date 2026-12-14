struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_0000000140064A00(void* pEntry);   // 0x0000000140064A00

struct Element_140C49070
{
    char _unk0x00[0xB8];
    __forceinline ~Element_140C49070() noexcept { sub_0000000140064A00(this); }
};

struct Array_140C49070
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    ~Array_140C49070()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

struct Object_140C49070
{
    Array_140C49070 tFirst;         // 0x00
    char _unk0x18[0x20];
    Array_140C49070 tSecond;        // 0x38
    char _unk0x50[0x28];
    Element_140C49070 aElements[16];    // 0x78

    ~Object_140C49070();
};

// 0x0000000140C49070
Object_140C49070::~Object_140C49070()
{
}
