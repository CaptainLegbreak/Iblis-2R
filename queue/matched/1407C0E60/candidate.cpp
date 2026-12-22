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

struct Object_1407C0E60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy(int nFlags);
};

struct Entry_1407C0E60
{
    Object_1407C0E60* pObject;                      // 0x00

    Object_1407C0E60* Release()
    {
        Object_1407C0E60* p = pObject;
        pObject = nullptr;
        return p;
    }
    Entry_1407C0E60(Entry_1407C0E60&& tOther) : pObject(tOther.Release()) {}
    ~Entry_1407C0E60()
    {
        if (pObject)
            pObject->Destroy(1);
    }
};

struct Vector_1407C0E60
{
    Entry_1407C0E60* pData;                         // 0x00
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
            Entry_1407C0E60* pNew = (Entry_1407C0E60*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1407C0E60), 0x10);
            Entry_1407C0E60* pOut = pNew;
            Entry_1407C0E60* pEnd = pData + nSize;
            for (Entry_1407C0E60* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1407C0E60(static_cast<Entry_1407C0E60&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1407C0E60* p = pData; p != pEnd; ++p)
                p->~Entry_1407C0E60();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_1407C0E60&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001407C0E60
void Vector_1407C0E60::PushBack(Entry_1407C0E60&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    if (nIndex < nSize)
        new (pData + nSize) Entry_1407C0E60(static_cast<Entry_1407C0E60&&>(pData[nIndex]));
    else
        new (pData + nSize) Entry_1407C0E60(static_cast<Entry_1407C0E60&&>(tValue));
    ++nSize;
}
