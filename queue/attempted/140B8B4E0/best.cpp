#include <intrin.h>
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268
extern bool g_0000000141E759AF;   // 0x0000000141E759AF

// What the map keeps; it goes through its virtual destructor.
struct Object_140B8B4E0
{
    virtual ~Object_140B8B4E0();
};
struct Node_140B8B4E0
{
    Node_140B8B4E0* pNext;                  // 0x00
    long long nKey;                         // 0x08
    Object_140B8B4E0* pObject;              // 0x10
};
struct Iterator_140B8B4E0
{
    Node_140B8B4E0* pNode;
    Node_140B8B4E0** ppBucket;
    Node_140B8B4E0** ppEnd;

    __forceinline Iterator_140B8B4E0(Node_140B8B4E0**& ppFirst, unsigned long long nCount)
    {
        ppBucket = ppFirst; ppEnd = ppFirst + nCount; pNode = *ppFirst;
        SkipEmpty();
    }
    __forceinline Node_140B8B4E0* Scan2()
    {
        Node_140B8B4E0* p;
        do
        {
            p = *ppBucket;
            if (p)
                break;
            ++ppBucket;
        } while (ppBucket < ppEnd);
        return p;
    }
    __forceinline void SkipEmpty()
    {
        if (!pNode)
        {
            for (++ppBucket; ppBucket < ppEnd; ++ppBucket)
            {
                pNode = *ppBucket;
                if (pNode)
                    break;
            }
        }
    }
};
struct HashMap_140B8B4E0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140B8B4E0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10

    __forceinline void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBucketCount; ++i)
            {
                Node_140B8B4E0* pNode = ppBuckets[i];
                while (pNode)
                {
                    Node_140B8B4E0* pNext = pNode->pNext;
                    sub_0000000140B3AC60()->Free(pNode);
                    pNode = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nSize = 0;
    }
};
extern HashMap_140B8B4E0 g_0000000141C38278;   // 0x0000000141C38278
// iblis: differs the number at this address is the first member of the map, which this unit uses as a whole

// Lets go of everything in the map, when the guard says that this one set it up.
// 0x0000000140B8B4E0
void sub_0000000140B8B4E0(const bool* pOwns)
{
    if (!*pOwns)
        return;
    _ReadBarrier();   // non-original: a barrier without code, so that the compiler saves rbp before it reads the count
    if (g_0000000141DCE268)
        GetCurrentThreadId();
    if (g_0000000141C38278.ppBuckets)
    {
        Iterator_140B8B4E0 it(g_0000000141C38278.ppBuckets, g_0000000141C38278.nBucketCount);
        Node_140B8B4E0* p = it.pNode;
        while (p)
        {
            delete p->pObject;
            p = p->pNext; if (p) continue; if (++it.ppBucket >= it.ppEnd) break; p = it.Scan2();
        }
    }
    g_0000000141C38278.Clear();
    g_0000000141E759AF = false;
}
