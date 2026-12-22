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

struct Object_1407C1970;
extern "C" __declspec(noreturn) void __cdecl terminate();
extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

// An owned object with a count of readers; it may only be destroyed empty and unread.
struct Entry_1407C1970
{
    Object_1407C1970* pObject;                      // 0x00
    std::atomic<unsigned long long> nReaders;   // 0x08
    unsigned long long n10;                 // 0x10

    Object_1407C1970* Release()
    {
        Object_1407C1970* p = pObject;
        pObject = nullptr;
        return p;
    }
    Entry_1407C1970(Entry_1407C1970&& tOther) : pObject(tOther.Release()), nReaders(0), n10(0) {}
    ~Entry_1407C1970()
    {
        if (pObject)
            terminate();
        while (nReaders.load())
            _mm_pause();
    }
};

struct Vector_1407C1970
{
    Entry_1407C1970* pData;                         // 0x00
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
            Entry_1407C1970* pNew = (Entry_1407C1970*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1407C1970), 0x10);
            Entry_1407C1970* pOut = pNew;
            Entry_1407C1970* pEnd = pData + nSize;
            for (Entry_1407C1970* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1407C1970(static_cast<Entry_1407C1970&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1407C1970* p = pData; p != pEnd; ++p)
                p->~Entry_1407C1970();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(Entry_1407C1970&& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001407C1970
void Vector_1407C1970::PushBack(Entry_1407C1970&& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1407C1970* pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Entry_1407C1970(static_cast<Entry_1407C1970&&>(pData[nIndex]));
    else
        new (pTo) Entry_1407C1970(static_cast<Entry_1407C1970&&>(tValue));
    ++nSize;
}
