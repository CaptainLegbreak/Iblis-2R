struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_00000001408FA330Inner
{
    char pad0[0x18];
    void* pCurrent;
    void* pFirst;
    void* pSecond;
};

void sub_00000001409ACAE0(sub_00000001408FA330Inner* pInner);   // 0x00000001409ACAE0

struct sub_00000001408FA330Strc
{
    char pad0[0x10];
    sub_00000001408FA330Inner inner;
};

// 0x00000001408FA330
void sub_00000001408FA330(sub_00000001408FA330Strc* p)
{
    sub_00000001408FA330Inner* pInner = &p->inner;
    sub_00000001409ACAE0(pInner);
    if (pInner->pFirst)
        sub_0000000140BB4BD0()->Free(pInner->pFirst);
    if (pInner->pSecond)
        sub_0000000140BB4BD0()->Free(pInner->pSecond);
    pInner->pFirst = nullptr;
    pInner->pSecond = nullptr;
    pInner->pCurrent = nullptr;
}
