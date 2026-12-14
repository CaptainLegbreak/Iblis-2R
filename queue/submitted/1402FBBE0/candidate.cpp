// Releases three owned buffers, last first: each goes back to the default allocator when its capacity is not
// negative, and its data pointer is cleared.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1402FBBE0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10
    long long n18;          // 0x18

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
            pData = 0;
        }
    }
};

struct Object_1402FBBE0
{
    Buffer_1402FBBE0 tFirst;        // 0x00
    Buffer_1402FBBE0 tSecond;       // 0x20
    Buffer_1402FBBE0 tThird;        // 0x40
};

// 0x00000001402FBBE0
void sub_00000001402FBBE0(Object_1402FBBE0* pObject)
{
    pObject->tThird.Release();
    pObject->tSecond.Release();
    pObject->tFirst.Release();
}
