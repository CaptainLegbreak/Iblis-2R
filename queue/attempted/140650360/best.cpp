// Clears a set of global tables: empties the shared-pointer array inside every 0x98-byte element, resets two global
// shared pointers, destroys the elements and empties their array, then frees every node of a global chained hash
// table and empties its buckets.

#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_140650360
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline void Release_140650360(RefCount_140650360* pCount)
{
        if (pCount)
        {
            if (_InterlockedDecrement(&pCount->nUses) == 0)
            {
                pCount->Destroy();
                if (_InterlockedDecrement(&pCount->nWeaks) == 0)
                    pCount->DeleteThis();
            }
        }
}

void sub_0000000140548190(void* pFirst, void* pLast);   // 0x0000000140548190
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct SharedPtr_140650360
{
    void* pObject;                          // 0x00
    RefCount_140650360* pRep;               // 0x08
};

struct SharedArray_140650360
{
    SharedPtr_140650360* pData;             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Clear()
    {
        sub_0000000140548190(pData, pData + nSize);
        nSize = 0;
    }
};

struct Element_140651A90;
struct Element_140650360
{
    char aUnk00[0x38];
    SharedArray_140650360 tShared;          // 0x38
    char aUnk50[0x48];
};

void sub_0000000140651A90(Element_140651A90* pFirst, Element_140651A90* pLast);   // 0x0000000140651A90

struct Node_140650360
{
    Node_140650360* pNext;                  // 0x00
};

extern Element_140650360* g_0000000141A86620;   // 0x0000000141A86620  elements
extern long long g_0000000141A86628;            // 0x0000000141A86628  element count
extern void* g_0000000141E28FB8;                // 0x0000000141E28FB8  shared pointer: object
extern RefCount_140650360* g_0000000141E28FC0;  // 0x0000000141E28FC0  shared pointer: reference count
extern void* g_0000000141E28FC8;                // 0x0000000141E28FC8  shared pointer: object
extern RefCount_140650360* g_0000000141E28FD0;  // 0x0000000141E28FD0  shared pointer: reference count
extern unsigned long long g_0000000141A865D8;   // 0x0000000141A865D8  bucket count
extern Node_140650360** g_0000000141A865E0;     // 0x0000000141A865E0  buckets
extern unsigned long long g_0000000141A865E8;   // 0x0000000141A865E8  node count

// 0x0000000140650360
void sub_0000000140650360()
{
    Element_140650360* pElement = g_0000000141A86620;
    Element_140650360* pEnd = pElement + g_0000000141A86628;
    while (pElement != pEnd)
    {
        pElement->tShared.Clear();
        ++pElement;
    }

    RefCount_140650360* pCount = g_0000000141E28FD0;
    g_0000000141E28FC8 = nullptr;
    g_0000000141E28FD0 = nullptr;
    Release_140650360(pCount);
    pCount = g_0000000141E28FC0;
    g_0000000141E28FB8 = nullptr;
    g_0000000141E28FC0 = nullptr;
    Release_140650360(pCount);

    sub_0000000140651A90(reinterpret_cast<Element_140651A90*>(g_0000000141A86620), reinterpret_cast<Element_140651A90*>(g_0000000141A86620 + g_0000000141A86628));
    g_0000000141A86628 = 0;

    if (g_0000000141A865E0)
    {
        for (unsigned long long i = 0; i < g_0000000141A865D8; ++i)
        {
            Node_140650360* pNode = g_0000000141A865E0[i];
            while (pNode)
            {
                Node_140650360* pNext = pNode->pNext;
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            g_0000000141A865E0[i] = nullptr;
        }
    }
    g_0000000141A865E8 = 0;
}
