struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

struct Table_1407DAF60;
void sub_00000001407DAF60(Table_1407DAF60* pThis);   // 0x00000001407DAF60

struct Object_1407DAE90
{
    unsigned char pad00[0x10];
    Buffer tFirst;                    // 0x10
    unsigned char pad28[0x38 - 0x28];
    Buffer tSecond;                   // 0x38
    unsigned char pad50[0x68 - 0x50];
    Buffer tThird;                    // 0x68
};

// 0x00000001407DAE90
void sub_00000001407DAE90(Object_1407DAE90* pThis)
{
    sub_00000001407DAF60((Table_1407DAF60*)((char*)pThis + 0x80));
    if (pThis->tThird.nCapacity >= 0)
    {
        void* pMemory = pThis->tThird.pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->tThird.pData = nullptr;
    }
    if (pThis->tSecond.nCapacity >= 0)
    {
        void* pMemory = pThis->tSecond.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    if (pThis->tFirst.nCapacity >= 0)
    {
        void* pMemory = pThis->tFirst.pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
}
