#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCounted_14064E4A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Release();
    int n08;                          // 0x08
    volatile long nUses;              // 0x0C
};

struct String_14064E4A0
{
    char* pData;                      // 0x00
    unsigned long long nLength;       // 0x08
    long long nCapacity;              // 0x10: negative while the buffer is not owned

    ~String_14064E4A0()
    {
        if (nCapacity >= 0)
        {
            char* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
};

struct RefPtr_14064E4A0
{
    RefCounted_14064E4A0* p;

    ~RefPtr_14064E4A0()
    {
        RefCounted_14064E4A0* pObject = p;
        if (pObject && _InterlockedExchangeAdd(&pObject->nUses, -1) == 1)
            pObject->Release();
    }
};

struct Node_14064E4A0
{
    Node_14064E4A0* pNext;            // 0x00
    String_14064E4A0 tName;           // 0x08
    char aUnk20[0xA8];
    RefPtr_14064E4A0 tRef;            // 0xC8
};

extern unsigned long long g_0000000141A865B8;    // 0x0000000141A865B8
extern Node_14064E4A0** g_0000000141A865C0;      // 0x0000000141A865C0
extern unsigned long long g_0000000141A865C8;    // 0x0000000141A865C8

// Clears the global hash map: frees every node of every bucket and empties the buckets.
// 0x000000014064E4A0
void sub_000000014064E4A0()
{
    if (g_0000000141A865C0)
    {
        for (unsigned long long nBucket = 0; nBucket < g_0000000141A865B8; ++nBucket)
        {
            Node_14064E4A0* pNode = g_0000000141A865C0[nBucket];
            while (pNode)
            {
                Node_14064E4A0* pNext = pNode->pNext;
                pNode->~Node_14064E4A0();
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            g_0000000141A865C0[nBucket] = 0;
        }
    }
    g_0000000141A865C8 = 0;
}
