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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1409CCB20;
struct Deleter_1409CCB20
{
    void operator()(Object_1409CCB20* pObject) const;   // 0x00000001409CCB20
};

typedef std::unique_ptr<Object_1409CCB20, Deleter_1409CCB20> Owner_1409CC810;

struct Vector_1409CC810
{
    Owner_1409CC810* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Owner_1409CC810* Begin() { return pData; }
    __forceinline Owner_1409CC810* End() { return pData + nSize; }
    static __forceinline void DestroyRange(Owner_1409CC810* p, Owner_1409CC810* pEnd)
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
            Owner_1409CC810* pNew = (Owner_1409CC810*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Owner_1409CC810), 0x10);
            Owner_1409CC810* pOut = pNew;
            Owner_1409CC810* pEnd = pData + nSize;
            for (Owner_1409CC810* p = pData; p != pEnd; ++p, ++pOut)
                new (pOut) Owner_1409CC810(static_cast<Owner_1409CC810&&>(*p));
            DestroyRange(pData, pData + nSize);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void Erase(Owner_1409CC810* pFirst, Owner_1409CC810* pLast)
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
// 0x00000001409CC810
void Vector_1409CC810::Resize(unsigned long long nNewSize)
{
    if (nNewSize < nSize)
        Erase(Begin() + nNewSize, End());
    else if (nNewSize > nSize)
    {
        Reserve(nNewSize);
        Owner_1409CC810* p = End();
        for (Owner_1409CC810* pEnd = pData + nNewSize; p != pEnd; ++p)
            new (p) Owner_1409CC810();
        nSize = nNewSize;
    }
}
