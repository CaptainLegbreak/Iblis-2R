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
unsigned long long* sub_00000001405C1200(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001405C1200
unsigned long long* sub_000000014057C900(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014057C900
// iblis: differs the same object seen through this vector element

// A callable kept in place or on the heap; the value 1 means empty.
struct Entry_1407BBF40
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char ab08[0x40];                        // 0x08

    Entry_1407BBF40(Entry_1407BBF40&& tOther) 
    {
        tSlot.nValue = 1;
        sub_00000001405C1200(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    Entry_1407BBF40(const Entry_1407BBF40& tOther) { sub_000000014057C900(&tSlot.nValue, &tOther.tSlot.nValue); }
    ~Entry_1407BBF40()
    {
        if (sub_0000000140069E80_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tSlot);
        }
    }
};

struct Vector_1407BBF40
{
    Entry_1407BBF40* pData;                         // 0x00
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
            Entry_1407BBF40* pNew = (Entry_1407BBF40*)sub_0000000140BB4BD0()->Allocate(nNew * sizeof(Entry_1407BBF40), 0x10);
            Entry_1407BBF40* pOut = pNew;
            Entry_1407BBF40* pEnd = pData + nSize;
            for (Entry_1407BBF40* p = pData; p != pEnd; ++pOut, ++p)
                new (pOut) Entry_1407BBF40(static_cast<Entry_1407BBF40&&>(*p));
            pEnd = pData + nSize;
            for (Entry_1407BBF40* p = pData; p != pEnd; ++p)
                p->~Entry_1407BBF40();
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    Entry_1407BBF40& EmplaceBack(const Entry_1407BBF40& tValue);
};

// Appends an element and returns it.
// 0x00000001407BBF40
Entry_1407BBF40& Vector_1407BBF40::EmplaceBack(const Entry_1407BBF40& tValue)
{
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Entry_1407BBF40* pTo = pData + nSize;
    new (pTo) Entry_1407BBF40(tValue);
    ++nSize;
    return *pTo;
}
