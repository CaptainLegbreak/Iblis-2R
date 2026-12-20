// Clears the locked hash table at 0x141D22620: frees every chained node (and its owned buffer), empties the
// buckets, resets the count and clears the element list, all under the table's SRW lock.
#include <windows.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct List_140C9F910;
void sub_0000000140C9F910(List_140C9F910* pList);   // 0x0000000140C9F910

struct HashNode_140C9F6C0
{
    HashNode_140C9F6C0* pNext;              // 0x00
    void* pData;                            // 0x08
    char pad10[0x8];                        // 0x10
    long long nCapacity;                    // 0x18
};

extern _RTL_SRWLOCK g_0000000141D22618;   // 0x0000000141D22618
extern char g_0000000141D22620[];   // 0x0000000141D22620
extern void* g_0000000141D22628;   // 0x0000000141D22628
extern unsigned long long g_0000000141D22630;   // 0x0000000141D22630
extern char g_0000000141D22640[];  // 0x0000000141D22640

// 0x0000000140C9F6C0
void sub_0000000140C9F6C0()
{
    AcquireSRWLockExclusive(&g_0000000141D22618);
    if (g_0000000141D22628)
    {
        for (unsigned long long i = 0; i < *reinterpret_cast<unsigned long long*>(g_0000000141D22620); ++i)
        {
            HashNode_140C9F6C0* pNode = reinterpret_cast<HashNode_140C9F6C0**>(g_0000000141D22628)[i];
            while (pNode)
            {
                HashNode_140C9F6C0* pNext = pNode->pNext;
                if (pNode->nCapacity >= 0)
                {
                    void* pData = pNode->pData;
                    sub_0000000140BB4BD0()->Free(pData);
                }
                sub_0000000140BB4BD0()->Free(pNode);
                pNode = pNext;
            }
            reinterpret_cast<HashNode_140C9F6C0**>(g_0000000141D22628)[i] = 0;
        }
    }
    g_0000000141D22630 = 0;
    sub_0000000140C9F910(reinterpret_cast<List_140C9F910*>(g_0000000141D22640));
    ReleaseSRWLockExclusive(&g_0000000141D22618);
}
