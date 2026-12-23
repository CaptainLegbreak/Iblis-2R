struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Pair_00000001410EA340;
void sub_00000001410EA340(Pair_00000001410EA340* pThis);   // 0x00000001410EA340

struct sub_00000001410EA2E0_Obj
{
    char pad0[0x58];
    void* pSecond;   // 0x58
    char pad60[8];
    long long nSecondCapacity;   // 0x68
    char pad70[0x10];
    void* pFirst;   // 0x80
    char pad88[8];
    long long nFirstCapacity;   // 0x90
};

// Frees the two string buffers, then runs the remaining member teardown.
// 0x00000001410EA2E0
void sub_00000001410EA2E0(sub_00000001410EA2E0_Obj* pThis)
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
    sub_00000001410EA340((Pair_00000001410EA340*)pThis);
}
