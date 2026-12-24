struct sub_0000000140B3AC60_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Release(void* pHandle) = 0;  // 0x20
};

struct sub_0000000140B3AC60_Buffer
{
    void* pData;                            // 0x00
    void* pUnk08;                           // 0x08
    long long nCapacity;                    // 0x10
};

struct Object_0000000140C2C850
{
    char aUnk00[0x10];
    sub_0000000140B3AC60_Buffer tFirst;     // 0x10
    sub_0000000140B3AC60_Buffer tSecond;    // 0x28
};

// 0x0000000140B3AC60
sub_0000000140B3AC60_Service* sub_0000000140B3AC60();

// Frees the two buffers at +0x28 and +0x10 through the allocator service when they own their memory.
// 0x0000000140C2C850
void sub_0000000140C2C850(Object_0000000140C2C850* pThis)
{
    if (pThis->tSecond.nCapacity >= 0)
    {
        void* pData = pThis->tSecond.pData;
        sub_0000000140B3AC60()->Release(pData);
        pThis->tSecond.pData = nullptr;
    }
    if (pThis->tFirst.nCapacity >= 0)
    {
        void* pData = pThis->tFirst.pData;
        sub_0000000140B3AC60()->Release(pData);
        pThis->tFirst.pData = nullptr;
    }
}
