// iblis: std:c++17
#include <memory>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

typedef std::unique_ptr<Object_140959F10, Deleter_140959F10> Owner_140959C00;

struct Vector_140959C00
{
    Owner_140959C00* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Owner_140959C00* Begin() { return pData; }
    __forceinline Owner_140959C00* End() { return pData + nSize; }
    static __forceinline void DestroyRange(Owner_140959C00* p, Owner_140959C00* pEnd)
    {
        for (; p != pEnd; ++p)
            p->~unique_ptr();
    }
    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Owner_140959C00* pNew = (Owner_140959C00*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Owner_140959C00), 0x10);
            Owner_140959C00* pOut = pNew;
            Owner_140959C00* pEnd = pData + nSize;
            for (Owner_140959C00* p = pData; p != pEnd; ++p, ++pOut)
                new (pOut) Owner_140959C00(static_cast<Owner_140959C00&&>(*p));
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Erase(Owner_140959C00* pFirst, Owner_140959C00* pLast)
    {
        if (pFirst != pLast)
        {
            DestroyRange(pFirst, pLast);
            nSize = pFirst - pData;
        }
    }
    void Resize(unsigned long long nNewSize);
};

// Resizes the array: destroys the owners past the new size, or grows and fills with empty ones.
// 0x0000000140959C00
void Vector_140959C00::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
        Erase(Begin() + nNewSize, End());
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        Owner_140959C00* p = End();
        for (Owner_140959C00* pEnd = pData + nNewSize; p != pEnd; ++p)
            new (p) Owner_140959C00();
        nSize = nNewSize;
    }
}
