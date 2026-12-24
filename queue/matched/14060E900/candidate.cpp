struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140603E40();   // 0x0000000140603E40
// iblis: differs takes this in rcx; the verified destructor prototype takes no parameters

struct sub_000000014060E900_Obj
{
    char pad0[0x570];
    void* pSecond;   // 0x570
    char pad578[8];
    long long nSecondCapacity;   // 0x580
    char pad588[0x278];
    void* pFirst;   // 0x800
    char pad808[8];
    long long nFirstCapacity;   // 0x810
};

// Frees the two string buffers, then runs the remaining member teardown.
// 0x000000014060E900
void sub_000000014060E900(sub_000000014060E900_Obj* pThis)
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
    ((void (*)(void*))sub_0000000140603E40)(pThis);
}
