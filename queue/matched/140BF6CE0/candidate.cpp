struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct sub_0000000140BF6CE0_Buffer
{
    void* pData;                            // 0x00
    void* pUnk08;                           // 0x08
    long long nCapacity;                    // 0x10
};

struct sub_0000000140BF6CE0_Object
{
    const void* pVtbl;                      // 0x00
    char pad08[0x28];
    sub_0000000140BF6CE0_Buffer tFirst;     // 0x30
    char pad48[0x100];
    sub_0000000140BF6CE0_Buffer tSecond;    // 0x148
};

// Destructor body: frees both buffers it owns, then leaves the base vtable in place.
// 0x0000000140BF6CE0
void sub_0000000140BF6CE0(sub_0000000140BF6CE0_Object* pThis)
{
    if (pThis->tSecond.nCapacity >= 0)
    {
        void* pData = pThis->tSecond.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->tFirst.nCapacity >= 0)
    {
        void* pData = pThis->tFirst.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    pThis->pVtbl = g_0000000141645A60;
}
