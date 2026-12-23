// iblis: std:c++17
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

#include <new>

inline void FreeMemory(void* pMemory)
{
    sub_0000000140BB4BD0()->Free(pMemory);
}

struct Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Layout_14008F6E0
{
    unsigned long long nSize;               // 0x00
    unsigned long long nAlign;              // 0x08
    bool bMovable;                          // 0x10
};

struct Callable_14008F6E0
{
    virtual void Destroy(int nFlags);
    virtual void Slot1();
    virtual void GetLayout(Layout_14008F6E0* pLayout);
    virtual void MoveTo(void* pMemory);
};

// A function object kept in place, or outside with the lowest bit of the pointer set.
struct Function_14008F6E0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
        unsigned char aStorage[0x28];
    };

    Callable_14008F6E0* Get()
    {
        if (bHeap)
            return (Callable_14008F6E0*)(nTagged & ~1ull);
        return (Callable_14008F6E0*)this;
    }

    void Reset()
    {
        Callable_14008F6E0* pCallable = Get();
        if (pCallable)
        {
            pCallable->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }

    void* Allocate(unsigned long long nSize, unsigned long long nAlign)
    {
        void* pMemory;
        if (nSize <= 0x28 && nAlign <= 8)
            pMemory = this;
        else
        {
            pMemory = sub_0000000140BB4BD0()->Allocate(nSize, 0x10);
            if (pMemory != this)
                nTagged = (unsigned long long)pMemory | 1;
        }
        return pMemory;
    }

    Function_14008F6E0(Function_14008F6E0&& tOther)
    {
        nTagged = 1;
        Callable_14008F6E0* pCallable = tOther.Get();
        if (pCallable)
        {
            Layout_14008F6E0 tLayout;
            pCallable->GetLayout(&tLayout);
            if (tLayout.bMovable && ((tLayout.nSize <= 0x28 && tLayout.nAlign <= 8) || !(tOther.bHeap)))
            {
                void* pMemory = Allocate(tLayout.nSize, tLayout.nAlign);
                pCallable->MoveTo(pMemory);
                tOther.Reset();
            }
            else
            {
                nTagged = (unsigned long long)tOther.Get() | 1;
                tOther.nTagged = 1;
            }
        }
    }
    ~Function_14008F6E0() { Reset(); }
};

struct Entry_14008F6E0
{
    Function_14008F6E0 tFunction;           // 0x00
    void* pContext;                         // 0x28
};

struct Array_14008F6E0
{
    Entry_14008F6E0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10, negative when the memory is not owned
};

// Moves the array's entries to new memory, destroys the old ones and frees the old memory when it was owned.
// 0x000000014008F6E0
void sub_000000014008F6E0(Array_14008F6E0* pArray, Entry_14008F6E0* pTo)
{
    Entry_14008F6E0* p = pArray->pData;
    Entry_14008F6E0* const pEnd = p + pArray->nCount;
    for (; p != pEnd; ++p, ++pTo)
        new (pTo) Entry_14008F6E0((Entry_14008F6E0&&)*p);
    Entry_14008F6E0* const qEnd = pArray->pData + pArray->nCount;
    Entry_14008F6E0* q = pArray->pData;
    for (; q != qEnd; ++q)
        q->~Entry_14008F6E0();
    if (pArray->nCapacity >= 0)
    {
        FreeMemory(pArray->pData);
        pArray->pData = nullptr;
    }
}
