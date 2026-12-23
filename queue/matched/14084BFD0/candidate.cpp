struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct Table_14084C0A0;
void sub_000000014084C0A0(Table_14084C0A0* pThis);   // 0x000000014084C0A0

struct Object_14084BFD0
{
    unsigned char pad00[0x10];
    Buffer tFirst;                    // 0x10
    unsigned char pad28[0x38 - 0x28];
    Buffer tSecond;                   // 0x38
    unsigned char pad50[0x68 - 0x50];
    Buffer tThird;                    // 0x68
};

// 0x000000014084BFD0
void sub_000000014084BFD0(Object_14084BFD0* pThis)
{
    sub_000000014084C0A0((Table_14084C0A0*)((char*)pThis + 0x80));
    if (pThis->tThird.nCapacity >= 0)
    {
        void* pMemory = pThis->tThird.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->tThird.pData = nullptr;
    }
    if (pThis->tSecond.nCapacity >= 0)
    {
        void* pMemory = pThis->tSecond.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    if (pThis->tFirst.nCapacity >= 0)
    {
        void* pMemory = pThis->tFirst.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
}
