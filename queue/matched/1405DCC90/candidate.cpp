#include <cstring>
// Constructs the entry: locks the given weak reference into a strong one (empty if it expired), and starts with an empty inline name and cleared counters.


#include <intrin.h>

struct RefCount_1405DBFC0
{
    void** pVtbl;
    volatile long nUses;                        // 0x08
    long nWeaks;                                // 0x0C
};

inline bool IncrementIfNonZero_1405DBFC0(RefCount_1405DBFC0* pRep)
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

struct WeakRef_1405DBFC0
{
    void* pObject;                              // 0x00
    RefCount_1405DBFC0* pRep;                   // 0x08
};

struct Entry_1405DBFC0
{
    void* pObject;                              // 0x00
    RefCount_1405DBFC0* pRep;                   // 0x08
    char* pName;                                // 0x10
    unsigned long long nNameSize;               // 0x18
    unsigned long long nNameCapacity;           // 0x20
    char szName[0xA0];                          // 0x28
    short nShort;                               // 0xC8
    int nValue;                                 // 0xCC
};
// 0x00000001405DBFC0
static __declspec(noinline) Entry_1405DBFC0* sub_00000001405DBFC0(Entry_1405DBFC0* pEntry, const WeakRef_1405DBFC0* pWeak)
{
    pEntry->pObject = pWeak->pObject;
    RefCount_1405DBFC0* pRep = pWeak->pRep;
    pEntry->pRep = pRep;
    if (pRep && !IncrementIfNonZero_1405DBFC0(pRep))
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

struct IAllocator_140B3AC60
{
    void** pVtbl;
};
IAllocator_140B3AC60* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the allocator is called through its function table here
struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct Node_1405DCC90
{
    Node_1405DCC90* pNext;                  // 0x00
    Node_1405DCC90* pPrev;                  // 0x08
    Entry_1405DBFC0 tEntry;                 // 0x10
};

struct List_1405DCC90
{
    Node_1405DCC90* pFirst;                 // 0x00
    Node_1405DCC90* pLast;                  // 0x08
    unsigned long long nCount;              // 0x10
};
extern char g_0000000141E07688[];   // 0x0000000141E07688
extern List_1405DCC90 g_00000001419973B0;   // 0x00000001419973B0

struct Owner_1405DCC90
{
    char aLock[8];                          // 0x00
    char pad08[0x18];
    int nValue;                             // 0x20
};

inline unsigned long long Length_1405DCC90(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
inline void Assign_1405DCC90(char** pString, const char* szText)
{
    String_1400357E0* pName = reinterpret_cast<String_1400357E0*>(pString);
    pName->assign(szText, { Length_1405DCC90(szText) });
}

// Sets the owner's value under its lock and adds an entry for it (with the name and three flags) at the front of
// the global list.
// 0x00000001405DCC90
bool sub_00000001405DCC90(const WeakRef_1405DBFC0* pWeak, const char* szName, bool bFirst, bool bSecond, int nValue, bool bThird)
{
    AcquireSRWLockExclusive(g_0000000141E07688);
    Owner_1405DCC90* pOwner = (Owner_1405DCC90*)pWeak->pObject;
    AcquireSRWLockExclusive(pOwner->aLock);
    pOwner->nValue = nValue;
    ReleaseSRWLockExclusive(pOwner->aLock);
    IAllocator_140B3AC60* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_140B3AC60*, unsigned long long, unsigned long long) = (void* (*)(IAllocator_140B3AC60*, unsigned long long, unsigned long long))pAllocator->pVtbl[1];
    Node_1405DCC90* pNode = (Node_1405DCC90*)pfnAlloc(pAllocator, sizeof(Node_1405DCC90), 16);
    sub_00000001405DBFC0(&pNode->tEntry, pWeak);
    pNode->pNext = g_00000001419973B0.pFirst;
    pNode->pPrev = (Node_1405DCC90*)&g_00000001419973B0;
    g_00000001419973B0.pFirst = pNode;
    pNode->pNext->pPrev = pNode;
    ++g_00000001419973B0.nCount;
    Assign_1405DCC90(&pNode->tEntry.pName, szName);
    pNode->tEntry.nValue = bThird;
    ((unsigned char*)&pNode->tEntry.nShort)[0] = bFirst;
    ((unsigned char*)&pNode->tEntry.nShort)[1] = bSecond;
    ReleaseSRWLockExclusive(g_0000000141E07688);
    return true;
}
