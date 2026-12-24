struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_000000014005FB00(void* pEntry);   // 0x000000014005FB00

struct Element_140BCDC40
{
    char _unk0x00[0xB8];
    __forceinline ~Element_140BCDC40() noexcept { sub_000000014005FB00(this); }
};

struct Array_140BCDC40
{
    void* pData;                    // 0x00
    unsigned long long nCount;      // 0x08
    long long nCapacity;            // 0x10
    ~Array_140BCDC40()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

struct Object_140BCDC40
{
    Array_140BCDC40 tFirst;         // 0x00
    char _unk0x18[0x20];
    Array_140BCDC40 tSecond;        // 0x38
    char _unk0x50[0x28];
    Element_140BCDC40 aElements[16];    // 0x78

    ~Object_140BCDC40();
};

// 0x0000000140BCDC40
Object_140BCDC40::~Object_140BCDC40()
{
}
