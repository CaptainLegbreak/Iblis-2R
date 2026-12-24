struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pData);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Pair_0000000141066070;
void sub_0000000141066070(Pair_0000000141066070* pThis);   // 0x0000000141066070

struct sub_0000000141066010_Obj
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
// 0x0000000141066010
void sub_0000000141066010(sub_0000000141066010_Obj* pThis)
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
    sub_0000000141066070((Pair_0000000141066070*)pThis);
}
