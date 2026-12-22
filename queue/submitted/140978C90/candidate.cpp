// Grows a vector of 0x58-byte strings (64-byte inline buffer) to hold at least nCount, by half its capacity when
// that is more: moves the strings into the new storage, frees the old strings' heap text and the old storage.
struct IAllocator_1408D6DB0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Allocator_140978C90;
struct AllocTable_140978C90 { void* slot0; void* slot1; void* slot2; void* slot3; void (*free)(Allocator_140978C90*, void*); };
struct Allocator_140978C90 { AllocTable_140978C90* table; };
static inline void FreeMemory_140978C90(void* pData)
{
    Allocator_140978C90* a = reinterpret_cast<Allocator_140978C90*>(sub_0000000140BB4BD0());
    a->table->free(a, pData);
}

struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (!bLocal)
            FreeMemory_140978C90(pData);
    }
};

#include <new>

struct Vector_140978C90
{
    Inner_14051EDB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void sub_0000000140978C90(unsigned long long nCount);
};

// 0x0000000140978C90
void Vector_140978C90::sub_0000000140978C90(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Inner_14051EDB0* pNew;
        unsigned long long nBytes = nNew * sizeof(Inner_14051EDB0);
        if (nBytes == 0)
            pNew = nullptr;
        else
            pNew = (Inner_14051EDB0*)reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Alloc(nBytes, 8);
        Inner_14051EDB0* pOut = pNew;
        Inner_14051EDB0* pEnd = pData + nSize;
        for (Inner_14051EDB0* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(*p));
        pEnd = pData + nSize;
        for (Inner_14051EDB0* p = pData; p != pEnd; ++p)
            p->~Inner_14051EDB0();
        if (!bFixed && pData)
            reinterpret_cast<IAllocator_1408D6DB0*>(&g_0000000141D0CEA0)->Free(pData);
        pData = pNew;
        bFixed = 0;
    }
}
