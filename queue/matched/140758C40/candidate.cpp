#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct InnerA_140758C40
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~InnerA_140758C40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
            pData = 0;
        }
    }
};

struct InnerB_140758C40
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;

    ~InnerB_140758C40()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Outer_140758C40
{
    void* p00;
    InnerA_140758C40 tA;
    InnerB_140758C40 tB;
};

// 0x0000000140758C40
Outer_140758C40* sub_0000000140758C40(Outer_140758C40* pObj)
{
    pObj->~Outer_140758C40();
    IAllocator* pAlloc = GetAllocator();
    if (pObj)
        pAlloc->Free(pObj);
    return pObj;
}
