// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
#include <new>

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_14008F6E0
{
    virtual void Destroy(int nFlags);
};
// A function object kept in place, or outside with the lowest bit of the pointer set.
union Tag_14008F450
{
    unsigned char bHeap : 1;
    unsigned long long nTagged;
};
struct Function_14008F6E0
{
    unsigned char aStorage[0x28];           // 0x00
    __forceinline Function_14008F6E0() : aStorage{} { Tag().nTagged = 1; }
    __forceinline Tag_14008F450& Tag() { return *(Tag_14008F450*)this; }
    __forceinline Function_14008F6E0(const Function_14008F6E0& tOther) { Tag().nTagged = 1; Copy(tOther); }
    __forceinline Function_14008F6E0& operator=(const Function_14008F6E0& tOther)
    {
        if (&tOther != this)
            Copy(tOther);
        return *this;
    }
    __forceinline void Copy(const Function_14008F6E0& tOther) { sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther); }
    __forceinline Callable_14008F6E0* Get()
    {
        if (Tag().bHeap)
            return (Callable_14008F6E0*)(Tag().nTagged & ~1ull);
        return (Callable_14008F6E0*)this;
    }
    __forceinline void Reset()
    {
        Callable_14008F6E0* pCallable = Get();
        if (pCallable)
        {
            pCallable->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline ~Function_14008F6E0() { Reset(); }
};
struct Entry_14008F6E0
{
    Function_14008F6E0 tFunction;           // 0x00
    void* pContext;                         // 0x28
};
struct Array_14008F6E0;
void sub_000000014008F6E0(Array_14008F6E0* pArray, Entry_14008F6E0* pTo);   // 0x000000014008F6E0
__forceinline Entry_14008F6E0* AllocateEntries(unsigned long long nCount)
{
    return (Entry_14008F6E0*)sub_0000000140BB4BD0()->Allocate(nCount * sizeof(Entry_14008F6E0), 0x10);
}
struct Array_14008F6E0
{
    Entry_14008F6E0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;       // set when the memory is not owned

    __forceinline void Reserve(unsigned long long nNeeded)
    {
        if (nNeeded > nCapacity)
        {
            unsigned long long nNew = nCapacity + (nCapacity >> 1);
            if (nNew < nNeeded)
                nNew = nNeeded;
            nCapacity = nNew;
            Entry_14008F6E0* pNew = AllocateEntries(nNew);
            sub_000000014008F6E0(this, pNew);
            bNotOwned = 0;
            pData = pNew;
        }
    }
    __forceinline void Add(const Entry_14008F6E0& tEntry)
    {
        unsigned long long nIndex = &tEntry - pData;
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        Entry_14008F6E0* pSlot = &pData[nCount];
        if (nIndex < nCount)
            new (pSlot) Entry_14008F6E0(pData[nIndex]);
        else
            new (pSlot) Entry_14008F6E0(tEntry);
        ++nCount;
    }
};
struct Callbacks_14008F450
{
    Array_14008F6E0 tEntries;               // 0x00
    unsigned long long nNextId;             // 0x18

    unsigned long long sub_000000014008F450(const Function_14008F6E0& tFunction);
};

// 0x000000014008F450
unsigned long long Callbacks_14008F450::sub_000000014008F450(const Function_14008F6E0& tFunction)
{
    Entry_14008F6E0 tEntry;
    tEntry.tFunction = tFunction;
    tEntry.pContext = (void*)nNextId++;
    tEntries.Add(tEntry);
    return (unsigned long long)tEntry.pContext;
}
