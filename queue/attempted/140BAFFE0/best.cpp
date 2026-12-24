// Move-constructs a tree value (a type byte, an int and an array of child values): takes over the other's child
// storage when it owns it, otherwise moves the children one by one into new storage of exactly their count.

#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

struct Value_140BAFFE0
{
    unsigned char nType;                        // 0x00
    int nValue;                                 // 0x04
    Value_140BAFFE0* pChildren;                 // 0x08
    unsigned long long nChildren;               // 0x10
    unsigned long long nCapacity : 63;          // 0x18
    unsigned long long bNotOwned : 1;

    Value_140BAFFE0(Value_140BAFFE0&& other);
};

// 0x0000000140BAFFE0
Value_140BAFFE0::Value_140BAFFE0(Value_140BAFFE0&& other)
    : nType(other.nType), nValue(other.nValue), pChildren(nullptr), nChildren(0)
{
    nCapacity = 0;
    bNotOwned = 0;
    Value_140BAFFE0* pFirst = other.pChildren;
    if (!other.bNotOwned)
    {
        pChildren = pFirst;
        nChildren = other.nChildren;
        nCapacity = other.nCapacity;
        bNotOwned = 0;
        other.nCapacity = 0;
        other.pChildren = nullptr;
        other.nChildren = 0;
        return;
    }

    Value_140BAFFE0* pLast = pFirst + other.nChildren;
    long long nCount = pLast - pFirst;
    DamageAllocator* pAllocator = reinterpret_cast<DamageAllocator*>(sub_0000000140B3AC60());
    auto pfnAlloc = pAllocator->pVTable->pfAlloc;
    pChildren = (Value_140BAFFE0*)pfnAlloc(pAllocator, nCount * sizeof(Value_140BAFFE0), 16);
    nCapacity = nCount;
    bNotOwned = 0;
    Value_140BAFFE0* pNew = pChildren;
    for (Value_140BAFFE0* pIt = pFirst; pIt != pLast; ++pIt)
        new (pNew + (pIt - pFirst)) Value_140BAFFE0(static_cast<Value_140BAFFE0&&>(*pIt));
    nChildren = nCount;
}
