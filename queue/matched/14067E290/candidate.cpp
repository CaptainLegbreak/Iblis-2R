struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_00000001406736F0();   // 0x00000001406736F0
// iblis: differs takes this in rcx; the verified destructor prototype takes no parameters

struct sub_000000014067E290_Obj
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
// 0x000000014067E290
void sub_000000014067E290(sub_000000014067E290_Obj* pThis)
{
    if (pThis->nFirstCapacity >= 0)
    {
        void* pData = pThis->pFirst;
        sub_0000000140BB4BD0()->Free(pData);
    }
    if (pThis->nSecondCapacity >= 0)
    {
        void* pData = pThis->pSecond;
        sub_0000000140BB4BD0()->Free(pData);
    }
    ((void (*)(void*))sub_00000001406736F0)(pThis);
}
