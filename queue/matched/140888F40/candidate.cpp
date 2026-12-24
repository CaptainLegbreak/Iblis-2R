struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_0000000140888F40Inner
{
    char pad0[0x18];
    void* pCurrent;
    void* pFirst;
    void* pSecond;
};

void sub_0000000140939E90(sub_0000000140888F40Inner* pInner);   // 0x0000000140939E90

struct sub_0000000140888F40Strc
{
    char pad0[0x10];
    sub_0000000140888F40Inner inner;
};

// 0x0000000140888F40
void sub_0000000140888F40(sub_0000000140888F40Strc* p)
{
    sub_0000000140888F40Inner* pInner = &p->inner;
    sub_0000000140939E90(pInner);
    if (pInner->pFirst)
        sub_0000000140B3AC60()->Free(pInner->pFirst);
    if (pInner->pSecond)
        sub_0000000140B3AC60()->Free(pInner->pSecond);
    pInner->pFirst = nullptr;
    pInner->pSecond = nullptr;
    pInner->pCurrent = nullptr;
}
