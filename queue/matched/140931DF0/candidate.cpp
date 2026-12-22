// iblis: std:c++17
#include <atomic>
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

struct Object_140931DF0;
struct Deleter_140931DF0
{
    void operator()(Object_140931DF0* pObject) const;   // 0x0000000140932C60
};

struct Entry_140931DF0
{
    Object_140931DF0* pObject;                      // 0x00

    Object_140931DF0* Release()
    {
        Object_140931DF0* p = pObject;
        pObject = nullptr;
        return p;
    }
    Entry_140931DF0(Entry_140931DF0&& tOther) : pObject(tOther.Release()) {}
    ~Entry_140931DF0()
    {
        if (pObject)
            Deleter_140931DF0()(pObject);
    }
};

struct Vector_140931DF0
{
    Entry_140931DF0* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nRequired)
                nNew = nRequired;
            nCapacity = nNew;
            Entry_140931DF0* pNew = (Entry_140931DF0*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_140931DF0), 0x10);
            Entry_140931DF0* pOut = pNew;
            Entry_140931DF0* pEnd = pData + nSize;
            for (Entry_140931DF0* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_140931DF0(static_cast<Entry_140931DF0&&>(*p));
            pEnd = pData + nSize;
            for (Entry_140931DF0* p = pData; p != pEnd; ++p)
                p->~Entry_140931DF0();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_140931DF0&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x0000000140931DF0
void Vector_140931DF0::PushBack(Entry_140931DF0&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_140931DF0(static_cast<Entry_140931DF0&&>(pData[nIndex]));
    else
        new (pData + nSize) Entry_140931DF0(static_cast<Entry_140931DF0&&>(tValue));
    ++nSize;
}
