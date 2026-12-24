struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_140959F10;
struct Deleter_140959F10
{
    void operator()(Object_140959F10* pObject) const;   // 0x0000000140959F10
};

struct PointerArray_140959DC0
{
    Object_140959F10** pData;              // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of owned pointers: destroys each live item, then frees the storage when the array owns it.
// 0x0000000140959DC0
void sub_0000000140959DC0(PointerArray_140959DC0* pArray)
{
    for (Object_140959F10** p = pArray->pData, **pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
    {
        if (*p)
            Deleter_140959F10()(*p);
    }
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
