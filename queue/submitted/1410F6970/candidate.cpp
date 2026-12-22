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

struct sub_0000000140069E80_Object
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    sub_0000000140069E80_Object* Get()
    {
        return bHeap ? (sub_0000000140069E80_Object*)(nValue & ~1ull) : (sub_0000000140069E80_Object*)this;
    }
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0
void* Payload_1413832F0(void* pTo, const void* pFrom);   // 0x000000014008D6F0
// iblis: differs the same object seen through this vector element

// A callable kept in place or on the heap; the value 1 means empty.
struct Entry_1410F6970
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char ab08[0x20];                        // 0x08

    Entry_1410F6970(Entry_1410F6970&& tOther) { sub_000000014006B8F0(&tSlot.nValue, &tOther.tSlot.nValue); }
    Entry_1410F6970(const Entry_1410F6970& tOther) { Payload_1413832F0(&tSlot.nValue, &tOther.tSlot.nValue); }
    ~Entry_1410F6970()
    {
        if (sub_0000000140069E80_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tSlot);
        }
    }
};

struct Vector_1410F6970
{
    Entry_1410F6970* pData;                         // 0x00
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
            Entry_1410F6970* pNew = (Entry_1410F6970*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1410F6970), 0x10);
            Entry_1410F6970* pOut = pNew;
            Entry_1410F6970* pEnd = pData + nSize;
            for (Entry_1410F6970* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1410F6970(static_cast<Entry_1410F6970&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1410F6970* p = pData; p != pEnd; ++p)
                p->~Entry_1410F6970();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_1410F6970& tValue);
};

// Appends an element, which may be one of the vector's own.
// 0x00000001410F6970
void Vector_1410F6970::PushBack(const Entry_1410F6970& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    new (pData + nSize) Entry_1410F6970(nIndex < nSize ? pData[nIndex] : tValue);
    ++nSize;
}
