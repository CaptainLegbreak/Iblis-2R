#include <chrono>
#include <utility>
#include <cstring>
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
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

unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

// A callable kept in place or on the heap; the value 1 means empty.
struct Function_1408D2E10
{
    Tagged14005F1C0 tSlot;                  // 0x00
    char ab08[0x20];                        // 0x08

    Function_1408D2E10(Function_1408D2E10&& tOther)
    {
        tSlot.nValue = 1;
        sub_000000014008F8C0(&tSlot.nValue, &tOther.tSlot.nValue);
    }
    ~Function_1408D2E10()
    {
        if (sub_0000000140069E80_Object* pHeld = tSlot.Get())
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tSlot);
        }
    }
};

struct Entry_1408D2E10
{
    struct Key { float x; float y; } tKey;  // 0x00
    Function_1408D2E10 tFunction;                 // 0x08

    Entry_1408D2E10(Entry_1408D2E10&& tOther) : tKey(tOther.tKey), tFunction(static_cast<Function_1408D2E10&&>(tOther.tFunction)) {}
};

struct Vector_00000001408D2E10
{
    Entry_1408D2E10* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);
};

// Grows the vector to hold at least nRequired elements: copies them into a new block, then destroys the old ones.
// 0x00000001408D2E10
void Vector_00000001408D2E10::Reserve(unsigned long long nRequired)
{
    if (nRequired > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nRequired)
            nNew = nRequired;
        nCapacity = nNew;
        IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
        void* (*pfnAllocate)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
            (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
        Entry_1408D2E10* pNew = (Entry_1408D2E10*)pfnAllocate(pAllocator, nNew * sizeof(Entry_1408D2E10), 16);
        Entry_1408D2E10* pOut = pNew;
        Entry_1408D2E10* pEnd = pData + nSize;
        for (Entry_1408D2E10* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Entry_1408D2E10(static_cast<Entry_1408D2E10&&>(*p));
        pEnd = pData + nSize;
        for (Entry_1408D2E10* p = pData; p != pEnd; ++p)
            p->~Entry_1408D2E10();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        pData = pNew;
        bNotOwned = 0;
    }
}
