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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_1405E0A90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};

inline void Release_1405E0A90(RefCount_1405E0A90* pCount)
{
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                const long nOld = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nOld - 1 == 0)
                    pCount->DeleteThis();
            }
        }
}

void sub_00000001404D9940(void* pFirst, void* pLast);   // 0x00000001404D9940
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct SharedPtr_1405E0A90
{
    void* pObject;                          // 0x00
    RefCount_1405E0A90* pRep;               // 0x08
};

struct SharedArray_1405E0A90
{
    SharedPtr_1405E0A90* pData;             // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Clear()
    {
        sub_00000001404D9940(pData, pData + nSize);
        nSize = 0;
    }
};

struct Element_1405E21C0;
struct Element_1405E0A90
{
    char aUnk00[0x38];
    SharedArray_1405E0A90 tShared;          // 0x38
    char aUnk50[0x48];
};

void sub_00000001405E21C0(Element_1405E21C0* pFirst, Element_1405E21C0* pLast);   // 0x00000001405E21C0

struct Node_1405E0A90
{
    Node_1405E0A90* pNext;                  // 0x00
};

static Element_1405E0A90* g_0000000141997420;   // 0x0000000141997420
// iblis: differs the first word of that array: its data pointer, read here without the array around it
extern long long g_0000000141997428;            // 0x0000000141997428
extern void* g_0000000141D39D38;                // 0x0000000141D39D38
extern RefCount_1405E0A90* g_0000000141D39D40;  // 0x0000000141D39D40
// iblis: differs the same shared pointer's reference count, on this unit's own view of it
extern void* g_0000000141D39D48;                // 0x0000000141D39D48
extern RefCount_1405E0A90* g_0000000141D39D50;  // 0x0000000141D39D50
// iblis: differs the same shared pointer's reference count, on this unit's own view of it
extern unsigned long long g_0000000141997400;   // 0x0000000141997400
extern Node_1405E0A90** g_0000000141997408;     // 0x0000000141997408
// iblis: differs the same bucket array, on this unit's own view of its nodes
extern unsigned long long g_0000000141997410;   // 0x0000000141997410

// 0x00000001405E0A90
void sub_00000001405E0A90()
{
    Element_1405E0A90* pElement = g_0000000141997420;
    Element_1405E0A90* pEnd = pElement + g_0000000141997428;
    while (pElement != pEnd)
    {
        pElement->tShared.Clear();
        ++pElement;
    }

    RefCount_1405E0A90* pCount = g_0000000141D39D50;
    g_0000000141D39D48 = nullptr;
    g_0000000141D39D50 = nullptr;
    Release_1405E0A90(pCount);
    pCount = g_0000000141D39D40;
    g_0000000141D39D38 = nullptr;
    g_0000000141D39D40 = nullptr;
    Release_1405E0A90(pCount);

    sub_00000001405E21C0(reinterpret_cast<Element_1405E21C0*>(g_0000000141997420), reinterpret_cast<Element_1405E21C0*>(g_0000000141997420 + g_0000000141997428));
    g_0000000141997428 = 0;

    if (g_0000000141997408)
    {
        for (unsigned long long i = 0; i < g_0000000141997400; ++i)
        {
            Node_1405E0A90* pNode = g_0000000141997408[i];
            while (pNode)
            {
                Node_1405E0A90* pNext = pNode->pNext;
                sub_0000000140B3AC60()->Free(pNode);
                pNode = pNext;
            }
            g_0000000141997408[i] = nullptr;
        }
    }
    g_0000000141997410 = 0;
}
