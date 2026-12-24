struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_00000001405F7690(void* pThis);   // 0x00000001405F7690
// iblis: differs the tail callee is the matched destructor, called with this in rcx

struct sub_0000000140186690_Obj
{
    char pad0[0x88];
    void* pSecond;   // 0x88
    char pad90[8];
    long long nSecondCapacity;   // 0x98
    char padA0[0x160];
    void* pFirst;   // 0x200
    char pad208[8];
    long long nFirstCapacity;   // 0x210
};

// Frees the two string buffers, then runs the remaining member teardown.
// 0x0000000140186690
void sub_0000000140186690(sub_0000000140186690_Obj* pThis)
{
    if (pThis->nFirstCapacity >= 0)
    {
        void* pData = pThis->pFirst;
        sub_0000000140B3AC60()->Free(pData);
    }
    if (pThis->nSecondCapacity >= 0)
    {
        void* pData = pThis->pSecond;
        sub_0000000140B3AC60()->Free(pData);
    }
    sub_00000001405F7690(pThis);
}
