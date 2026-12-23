#include <cstring>
// Constructs the entry: locks the given weak reference into a strong one (empty if it expired), and starts with an empty inline name and cleared counters.


#include <intrin.h>

struct RefCount_14064B770
{
    void** pVtbl;
    volatile long nUses;                        // 0x08
    long nWeaks;                                // 0x0C
};

inline bool IncrementIfNonZero_14064B770(RefCount_14064B770* pRep)
{
    long nCount = pRep->nUses;
    while (nCount != 0)
    {
        long nOld = _InterlockedCompareExchange(&pRep->nUses, nCount + 1, nCount);
        if (nOld == nCount)
            return true;
        nCount = nOld;
    }
    return false;
}

struct WeakRef_14064B770
{
    void* pObject;                              // 0x00
    RefCount_14064B770* pRep;                   // 0x08
};

struct Entry_14064B770
{
    void* pObject;                              // 0x00
    RefCount_14064B770* pRep;                   // 0x08
    char* pName;                                // 0x10
    unsigned long long nNameSize;               // 0x18
    unsigned long long nNameCapacity;           // 0x20
    char szName[0xA0];                          // 0x28
    short nShort;                               // 0xC8
    int nValue;                                 // 0xCC
};
// 0x000000014064B770
static __declspec(noinline) Entry_14064B770* sub_000000014064B770(Entry_14064B770* pEntry, const WeakRef_14064B770* pWeak)
{
    pEntry->pObject = pWeak->pObject;
    RefCount_14064B770* pRep = pWeak->pRep;
    pEntry->pRep = pRep;
    if (pRep && !IncrementIfNonZero_14064B770(pRep))
        pEntry->pObject = 0;
    pEntry->nNameSize = 0;
    pEntry->pName = pEntry->szName;
    pEntry->pName[0] = '\0';
    pEntry->nNameCapacity = 0x800000000000009Aull;
    pEntry->nShort = 0;
    pEntry->nValue = 0;
    return pEntry;
}

extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct IAllocator_140BB4BD0
{
    void** pVtbl;
};
IAllocator_140BB4BD0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs the allocator is called through its function table here
struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nLength);   // 0x0000000140069E00

struct Node_14064C5B0
{
    Node_14064C5B0* pNext;                  // 0x00
    Node_14064C5B0* pPrev;                  // 0x08
    Entry_14064B770 tEntry;                 // 0x10
};

struct List_14064C5B0
{
    Node_14064C5B0* pFirst;                 // 0x00
    Node_14064C5B0* pLast;                  // 0x08
    unsigned long long nCount;              // 0x10
};
extern char g_0000000141EF68F0[];   // 0x0000000141EF68F0
extern List_14064C5B0 g_0000000141A86588;   // 0x0000000141A86588

struct Owner_14064C5B0
{
    char aLock[8];                          // 0x00
    char pad08[0x18];
    int nValue;                             // 0x20
};

inline unsigned long long Length_14064C5B0(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
inline void Assign_14064C5B0(char** pString, const char* szText)
{
    String_140035890* pName = reinterpret_cast<String_140035890*>(pString);
    sub_0000000140069E00(pName, szText, { Length_14064C5B0(szText) });
}

// Sets the owner's value under its lock and adds an entry for it (with the name and three flags) at the front of
// the global list.
// 0x000000014064C5B0
bool sub_000000014064C5B0(const WeakRef_14064B770* pWeak, const char* szName, bool bFirst, bool bSecond, int nValue, bool bThird)
{
    AcquireSRWLockExclusive(g_0000000141EF68F0);
    Owner_14064C5B0* pOwner = (Owner_14064C5B0*)pWeak->pObject;
    AcquireSRWLockExclusive(pOwner->aLock);
    pOwner->nValue = nValue;
    ReleaseSRWLockExclusive(pOwner->aLock);
    IAllocator_140BB4BD0* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_140BB4BD0*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_140BB4BD0*, unsigned long long, unsigned long long))pAllocator->pVtbl[1];
    Node_14064C5B0* pNode = (Node_14064C5B0*)pfnAlloc(pAllocator, sizeof(Node_14064C5B0), 16);
    sub_000000014064B770(&pNode->tEntry, pWeak);
    pNode->pNext = g_0000000141A86588.pFirst;
    pNode->pPrev = (Node_14064C5B0*)&g_0000000141A86588;
    g_0000000141A86588.pFirst = pNode;
    pNode->pNext->pPrev = pNode;
    ++g_0000000141A86588.nCount;
    Assign_14064C5B0(&pNode->tEntry.pName, szName);
    pNode->tEntry.nValue = bThird;
    ((unsigned char*)&pNode->tEntry.nShort)[0] = bFirst;
    ((unsigned char*)&pNode->tEntry.nShort)[1] = bSecond;
    ReleaseSRWLockExclusive(g_0000000141EF68F0);
    return true;
}
