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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1408C0580;
struct Deleter_1408C0580
{
    void operator()(Object_1408C0580* pObject) const;   // 0x00000001408C13F0
};

struct Entry_1408C0580
{
    Object_1408C0580* pObject;                      // 0x00

    Object_1408C0580* Release()
    {
        Object_1408C0580* p = pObject;
        pObject = nullptr;
        return p;
    }
    Entry_1408C0580(Entry_1408C0580&& tOther) : pObject(tOther.Release()) {}
    ~Entry_1408C0580()
    {
        if (pObject)
            Deleter_1408C0580()(pObject);
    }
};

struct Vector_1408C0580
{
    Entry_1408C0580* pData;                         // 0x00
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
            Entry_1408C0580* pNew = (Entry_1408C0580*)sub_0000000140B3AC60()->Allocate(nNew * sizeof(Entry_1408C0580), 0x10);
            Entry_1408C0580* pOut = pNew;
            Entry_1408C0580* pEnd = pData + nSize;
            for (Entry_1408C0580* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1408C0580(static_cast<Entry_1408C0580&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1408C0580* p = pData; p != pEnd; ++p)
                p->~Entry_1408C0580();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_1408C0580&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001408C0580
void Vector_1408C0580::PushBack(Entry_1408C0580&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_1408C0580(static_cast<Entry_1408C0580&&>(pData[nIndex]));
    else
        new (pData + nSize) Entry_1408C0580(static_cast<Entry_1408C0580&&>(tValue));
    ++nSize;
}
