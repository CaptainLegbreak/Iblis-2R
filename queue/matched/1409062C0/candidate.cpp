// Grows a vector of 0x58-byte strings (64-byte inline buffer) to hold at least nCount, by half its capacity when
// that is more: moves the strings into the new storage, frees the old strings' heap text and the old storage.
struct IAllocator_1408658B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Allocator_1409062C0;
struct AllocTable_1409062C0 { void* slot0; void* slot1; void* slot2; void* slot3; void (*free)(Allocator_1409062C0*, void*); };
struct Allocator_1409062C0 { AllocTable_1409062C0* table; };
static inline void FreeMemory_1409062C0(void* pData)
{
    Allocator_1409062C0* a = reinterpret_cast<Allocator_1409062C0*>(sub_0000000140B3AC60());
    a->table->free(a, pData);
}

struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (!bLocal)
            FreeMemory_1409062C0(pData);
    }
};

#include <new>

struct Vector_1409062C0
{
    Inner_1404B0A80* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;          //      set: pData is storage the vector does not own

    void sub_00000001409062C0(unsigned long long nCount);
};

// 0x00000001409062C0
void Vector_1409062C0::sub_00000001409062C0(unsigned long long nCount)
{
    if (nCount > nCapacity)
    {
        unsigned long long nNew = nCapacity + nCapacity / 2;
        if (nNew < nCount)
            nNew = nCount;
        nCapacity = nNew;
        Inner_1404B0A80* pNew;
        unsigned long long nBytes = nNew * sizeof(Inner_1404B0A80);
        if (nBytes == 0)
            pNew = nullptr;
        else
            pNew = (Inner_1404B0A80*)reinterpret_cast<IAllocator_1408658B0*>(&g_0000000141C1DCD0)->Alloc(nBytes, 8);
        Inner_1404B0A80* pOut = pNew;
        Inner_1404B0A80* pEnd = pData + nSize;
        for (Inner_1404B0A80* p = pData; p != pEnd; ++pOut, ++p)
            new (pOut) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(*p));
        pEnd = pData + nSize;
        for (Inner_1404B0A80* p = pData; p != pEnd; ++p)
            p->~Inner_1404B0A80();
        if (!bFixed && pData)
            reinterpret_cast<IAllocator_1408658B0*>(&g_0000000141C1DCD0)->Free(pData);
        pData = pNew;
        bFixed = 0;
    }
}
