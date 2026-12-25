// iblis: std:c++17
// Hands out a model's entry with a user added, making it first when the path is new, and says whether it was known.
#include <new>

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** ppLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D5BE90;   // 0x0000000141D5BE90
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
struct alignas(8) Lists_1407CFDD0
{
    Lists_1407CFDD0();   // 0x00000001407CFDD0
    char a[0xE30];
};
struct Count_1407CF3C0
{
    long volatile n;
    __forceinline Count_1407CF3C0() : n(0) {}
};

struct Object_1407CDF10
{
    Object_1407CDF10() {}

    unsigned int nHash;                     // 0x000
    int nPad04;
    Lists_1407CFDD0 tLists;                 // 0x008
    Count_1407CF3C0 nUsers;                 // 0xE38
    void* pE40 = nullptr;                   // 0xE40
    void* pE48 = nullptr;                   // 0xE48
    void* pE50 = nullptr;                   // 0xE50
    unsigned char nE58 = 6;                 // 0xE58

};
void sub_00000001407CFAC0(int nHash);   // 0x00000001407CFAC0

struct ObjectRef_1407CDF10
{
    Object_1407CDF10* p;

    __forceinline ObjectRef_1407CDF10(Object_1407CDF10* q) : p(q)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers.n, 1);
    }
    __forceinline ObjectRef_1407CDF10(const ObjectRef_1407CDF10& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers.n, 1);
    }
    __forceinline ObjectRef_1407CDF10() : p(nullptr) {}
    __forceinline void Set(Object_1407CDF10* q)
    {
        p = q;
        if (p)
            _InterlockedExchangeAdd(&p->nUsers.n, 1);
    }
    __forceinline ~ObjectRef_1407CDF10()
    {
        if (p)
            sub_00000001407CFAC0(p->nHash);
    }
};
struct Acquired_1407CDF10
{
    ObjectRef_1407CDF10 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
struct UIntHashNode_14007C1C0
{
    UIntHashNode_14007C1C0* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct Node_1407D18D0
{
    UIntHashNode_14007C1C0* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Object_1407CDF10* pValue;               // 0x10
};
struct UIntHashTable_14007C1C0
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14007C1C0** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct BlzHashTable : UIntHashTable_14007C1C0
{
    void*& sub_00000001407D18D0(const unsigned int& nKey);   // 0x00000001407D18D0
};
extern char g_0000000141CFB090[];   // 0x0000000141CFB090


extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);   // 0x00000001414E2C00
#pragma intrinsic(memset)
unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
static inline unsigned char ToLower_1407CDF10(unsigned char c)
{
    return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}
__forceinline unsigned int HashText_1407CDF10(const char* szText)
{
    const unsigned char c = (unsigned char)*szText;
    if (c)
        return sub_00000001400C5D90(szText + 1, (0x811C9DC5 ^ ToLower_1407CDF10(c)) * 0x1000193);
    return 0x811C9DC5;
}

// The table's value for the hash. The callee uses the one global table and not its object argument, which the original
// no longer sets; its value isn't known.
__forceinline void*& Slot(const unsigned int& nHash)
{
    return static_cast<BlzHashTable*>(nullptr)->sub_00000001407D18D0(nHash);
}

// Makes the entry for a new path: one user for the table, another for whoever asked.
__forceinline Object_1407CDF10* Make(const unsigned int& nHash)
{
    void* p = sub_0000000140B4DC60(&g_0000000141D5BE90);
    memset(p, 0, sizeof(Object_1407CDF10));
    Object_1407CDF10* pObject = new (p) Object_1407CDF10;
    _InterlockedExchangeAdd(&pObject->nUsers.n, 1);
    Slot(nHash) = pObject;
    pObject->nHash = nHash;
    return pObject;
}

// 0x00000001407CF3C0
__declspec(noalias) Acquired_1407CDF10 sub_00000001407CF3C0(const char* pName)
{
    const unsigned int nHash = HashText_1407CDF10(pName);
    AcquireSRWLockExclusive((void**)g_0000000141CFB090);
    ObjectRef_1407CDF10 tObject(static_cast<Object_1407CDF10*>(Slot(nHash)));
    const bool bKnown = tObject.p != nullptr;
    if (!tObject.p)
        tObject.Set(Make(nHash));
    ReleaseSRWLockExclusive((void**)g_0000000141CFB090);
    return Acquired_1407CDF10{ tObject, bKnown };
}
