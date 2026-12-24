// Releases four owned buffers, last first: each goes back to the default allocator when its capacity is not
// negative, and its data pointer is cleared.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1402EACF0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
            pData = 0;
        }
    }
};

struct Object_1402EACF0
{
    char prefix[0x18];
    Buffer_1402EACF0 tFirst;        // 0x18
    Buffer_1402EACF0 tSecond;       // 0x30
    Buffer_1402EACF0 tThird;       // 0x48
    Buffer_1402EACF0 tFourth;      // 0x60
};

// 0x00000001402EACF0
void sub_00000001402EACF0(Object_1402EACF0* pObject)
{
    pObject->tFourth.Release();
    pObject->tThird.Release();
    pObject->tSecond.Release();
    pObject->tFirst.Release();
}
