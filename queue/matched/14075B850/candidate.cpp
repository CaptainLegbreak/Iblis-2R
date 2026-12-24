// Interns a string: finds it in the global list under the lock, or adds a copy at the front; returns the kept text.
#include <new>
#include <cstring>

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern _RTL_SRWLOCK g_0000000141D3AE28;   // 0x0000000141D3AE28

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

struct Inner_1404B0A80
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    Inner_1404B0A80(const char* szText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000F;
        aBuffer[0] = 0;
        unsigned long long n;
        if (*szText)
        {
            n = strlen(szText);
            nCapacity = 0x800000000000003F;
            ((String_1400357E0*)this)->reserve(n);
            if (n)
                memcpy(pData, szText, n);
        }
        else
        {
            n = 0;
            nCapacity = 0x800000000000003F;
            ((String_1400357E0*)this)->reserve(0);
        }
        pData[n] = 0;
        nSize = n;
    }
    ~Inner_1404B0A80()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            struct { char* v; } pMemoryHeld;   // non-original: a one-member struct decides the register
    pMemoryHeld.v = pData;
            sub_0000000140B3AC60()->Free(pMemoryHeld.v);
        }
    }
    int Compare(const char* szText) const
    {
        unsigned long long nLength = *szText ? strlen(szText) : 0;
        unsigned long long n = nLength < nSize ? nLength : nSize;
        if (n)
        {
            int nResult = memcmp(pData, szText, n);
            if (nResult)
                return nResult;
        }
        return static_cast<int>(nSize - nLength);
    }
};

struct List_14152B640
{
    List_14152B640* pPrev;                  // 0x00
    List_14152B640* pNext;                  // 0x08
};
struct Node_14075B850 : List_14152B640
{
    Inner_1404B0A80 tValue;                 // 0x10

    Node_14075B850(Inner_1404B0A80&& t) : tValue(static_cast<Inner_1404B0A80&&>(t)) {}
};
struct Iterator_14075B850
{
    List_14152B640* pLink;

    Iterator_14075B850(List_14152B640* p) : pLink(p) {}
    Inner_1404B0A80& operator*() const { return static_cast<Node_14075B850*>(pLink)->tValue; }
    Iterator_14075B850& operator++() { pLink = pLink->pNext; return *this; }
    bool operator!=(const Iterator_14075B850& t) const { return pLink != t.pLink; }
    bool operator==(const Iterator_14075B850& t) const { return pLink == t.pLink; }
};

extern List_14152B640 g_0000000141AD0BF8;   // 0x0000000141AD0BF8
extern unsigned long long g_0000000141AD0C08;   // 0x0000000141AD0C08

inline List_14152B640* Insert_14075B850(List_14152B640* pWhere, Inner_1404B0A80&& tValue)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    Node_14075B850* pNode = (Node_14075B850*)pfnAlloc(pAllocator, sizeof(Node_14075B850), 16);
    new (&pNode->tValue) Inner_1404B0A80(static_cast<Inner_1404B0A80&&>(tValue));
    pNode->pPrev = pWhere->pPrev;
    pNode->pNext = pWhere;
    pWhere->pPrev = pNode;
    pNode->pPrev->pNext = pNode;
    ++g_0000000141AD0C08;
    return pNode;
}

inline Iterator_14075B850 Find_14075B850(Iterator_14075B850 tFirst, Iterator_14075B850 tLast, const char* szText)
{
    for (; tFirst != tLast; ++tFirst)
    {
        if ((*tFirst).Compare(szText) == 0)
            break;
    }
    return tFirst;
}

// 0x000000014075B850
const char* sub_000000014075B850(const char* szText)
{
    AcquireSRWLockExclusive(&g_0000000141D3AE28);
    Iterator_14075B850 tFound = Find_14075B850(g_0000000141AD0BF8.pNext, &g_0000000141AD0BF8, szText);
    if (tFound == Iterator_14075B850(&g_0000000141AD0BF8))
        tFound = Insert_14075B850(g_0000000141AD0BF8.pNext, Inner_1404B0A80(szText));
    const char* szResult = (*tFound).pData;
    ReleaseSRWLockExclusive(&g_0000000141D3AE28);
    return szResult;
}
