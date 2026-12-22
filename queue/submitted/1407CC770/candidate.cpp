// Interns a string: finds it in the global list under the lock, or adds a copy at the front; returns the kept text.
#include <new>
#include <cstring>

struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern char g_0000000141E2A0D8[];   // 0x0000000141E2A0D8

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

struct Inner_14051EDB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x40];                     // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    Inner_14051EDB0(const char* szText)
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
            sub_000000014005CEC0((String_14005CEC0*)this, n);
            if (n)
                memcpy(pData, szText, n);
        }
        else
        {
            n = 0;
            nCapacity = 0x800000000000003F;
            sub_000000014005CEC0((String_14005CEC0*)this, 0);
        }
        pData[n] = 0;
        nSize = n;
    }
    ~Inner_14051EDB0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            struct { char* v; } pMemoryHeld;   // non-original: a one-member struct decides the register
    pMemoryHeld.v = pData;
            sub_0000000140BB4BD0()->Free(pMemoryHeld.v);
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

struct Link_1407CC770
{
    Link_1407CC770* pPrev;                  // 0x00
    Link_1407CC770* pNext;                  // 0x08
};
struct Node_1407CC770 : Link_1407CC770
{
    Inner_14051EDB0 tValue;                 // 0x10

    Node_1407CC770(Inner_14051EDB0&& t) : tValue(static_cast<Inner_14051EDB0&&>(t)) {}
};
struct Iterator_1407CC770
{
    Link_1407CC770* pLink;

    Iterator_1407CC770(Link_1407CC770* p) : pLink(p) {}
    Inner_14051EDB0& operator*() const { return static_cast<Node_1407CC770*>(pLink)->tValue; }
    Iterator_1407CC770& operator++() { pLink = pLink->pNext; return *this; }
    bool operator!=(const Iterator_1407CC770& t) const { return pLink != t.pLink; }
    bool operator==(const Iterator_1407CC770& t) const { return pLink == t.pLink; }
};

extern Link_1407CC770 g_0000000141BBC168;   // 0x0000000141BBC168
// iblis: differs the list's head is used here as a link of the list, not as the whole list object
extern unsigned long long g_0000000141BBC178;   // 0x0000000141BBC178

inline Link_1407CC770* Insert_1407CC770(Link_1407CC770* pWhere, Inner_14051EDB0&& tValue)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) =
        (void* (*)(IAllocator_415AEB00*, unsigned long long, unsigned long long))(*(void***)pAllocator)[1];
    Node_1407CC770* pNode = (Node_1407CC770*)pfnAlloc(pAllocator, sizeof(Node_1407CC770), 16);
    new (&pNode->tValue) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(tValue));
    pNode->pPrev = pWhere->pPrev;
    pNode->pNext = pWhere;
    pWhere->pPrev = pNode;
    pNode->pPrev->pNext = pNode;
    ++g_0000000141BBC178;
    return pNode;
}

inline Iterator_1407CC770 Find_1407CC770(Iterator_1407CC770 tFirst, Iterator_1407CC770 tLast, const char* szText)
{
    for (; tFirst != tLast; ++tFirst)
    {
        if ((*tFirst).Compare(szText) == 0)
            break;
    }
    return tFirst;
}

// 0x00000001407CC770
const char* sub_00000001407CC770(const char* szText)
{
    AcquireSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141E2A0D8);
    Iterator_1407CC770 tFound = Find_1407CC770(g_0000000141BBC168.pNext, &g_0000000141BBC168, szText);
    if (tFound == Iterator_1407CC770(&g_0000000141BBC168))
        tFound = Insert_1407CC770(g_0000000141BBC168.pNext, Inner_14051EDB0(szText));
    const char* szResult = (*tFound).pData;
    ReleaseSRWLockExclusive((_RTL_SRWLOCK*)g_0000000141E2A0D8);
    return szResult;
}
