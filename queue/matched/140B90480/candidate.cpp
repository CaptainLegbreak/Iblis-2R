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
    long long nSize;
    long long nCapacity;
};

static inline void FreeBuffer(Buffer* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}

struct Object_0000000140B90480
{
    char pad00[0x18];
    Buffer tFirst;     // +0x18
    char pad30[0x48];
    Buffer tSecond;    // +0x78
    char pad90[0x18];
    Buffer tThird;     // +0xA8
};

// 0x0000000140B90480
void sub_0000000140B90480(Object_0000000140B90480* pThis)
{
    FreeBuffer(&pThis->tThird);
    FreeBuffer(&pThis->tSecond);
    FreeBuffer(&pThis->tFirst);
}
