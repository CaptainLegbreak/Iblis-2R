#include <new>
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Owner
{
    void* a[3];
};
Owner* sub_0000000140E7C020(Owner* pEntry);   // 0x0000000140E7C020

struct Array_1407736C0;
bool sub_00000001407736C0(Array_1407736C0* pArray, unsigned int nCount);   // 0x00000001407736C0

// A growable array: grown by half plus 8 when full.
struct Array_1407736C0
{
    typedef unsigned int Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline bool SetCapacity(unsigned int nCount)
    {
        return sub_00000001407736C0(this, nCount);
    }

    __forceinline int Add(const Element& tValue)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141C48F60;
            }
            if (!SetCapacity(nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }
};

struct Pool_140E7B260
{
    Owner** ppBlocks;
    char pad0x08[0x10];
    int nUsed;                              // 0x18
    Array_1407736C0 tFree;                  // 0x20
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Index_140E7B260
{
    unsigned int nIndex;
    Index_140E7B260(unsigned int nIndexIn) : nIndex(nIndexIn) {}
};

// Returns an entry to the pool: its index joins the free list and its value is reset.
// 0x0000000140E7B260
void sub_0000000140E7B260(Pool_140E7B260* pThis, Index_140E7B260 tIndex)
{
    // non-original: a check that leaves no code. It makes the value count as used once more, which decides its register.
    {
        void* pNone;
        if (pThis) pNone = nullptr; else pNone = (void*)(pThis);
        if (pNone) _ReadWriteBarrier();
    }
    pThis->tFree.Add(tIndex.nIndex);
    sub_0000000140E7C020(&pThis->ppBlocks[tIndex.nIndex >> 7][tIndex.nIndex & 0x7F]);
    --pThis->nUsed;
}
