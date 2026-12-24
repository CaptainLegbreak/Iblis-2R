// iblis: std:c++17
// Hands out a model's entry with a user added, making it first when the path is new, and says whether it was known.
#include <new>

extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void** ppLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void** ppLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140BC7BB0_Object;
extern sub_0000000140BC7BB0_Object g_0000000141E4B140;   // 0x0000000141E4B140
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC8000
struct alignas(8) Lists_140840F30
{
    Lists_140840F30();   // 0x0000000140840F30
    char a[0xE30];
};
struct Count_140840520
{
    long volatile n;
    __forceinline Count_140840520() : n(0) {}
};

struct Object_14083F070
{
    Object_14083F070() {}

    unsigned int nHash;                     // 0x000
    int nPad04;
    Lists_140840F30 tLists;                 // 0x008
    Count_140840520 nUsers;                 // 0xE38
    void* pE40 = nullptr;                   // 0xE40
    void* pE48 = nullptr;                   // 0xE48
    void* pE50 = nullptr;                   // 0xE50
    unsigned char nE58 = 6;                 // 0xE58

};
void sub_0000000140840C20(int nHash);   // 0x0000000140840C20

struct ObjectRef_14083F070
{
    Object_14083F070* p;

    __forceinline ObjectRef_14083F070(Object_14083F070* q) : p(q)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers.n, 1);
    }
    __forceinline ObjectRef_14083F070(const ObjectRef_14083F070& t) : p(t.p)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nUsers.n, 1);
    }
    __forceinline ObjectRef_14083F070() : p(nullptr) {}
    __forceinline void Set(Object_14083F070* q)
    {
        p = q;
        if (p)
            _InterlockedExchangeAdd(&p->nUsers.n, 1);
    }
    __forceinline ~ObjectRef_14083F070()
    {
        if (p)
            sub_0000000140840C20(p->nHash);
    }
};
struct Acquired_14083F070
{
    ObjectRef_14083F070 tObject;            // 0x00
    bool bKnown;                            // 0x08
};
struct UIntHashNode_14008B260
{
    UIntHashNode_14008B260* pNext;                  // +0x00
    unsigned int nKey;                              // +0x08
};
struct Node_140842A40
{
    UIntHashNode_14008B260* pNext;          // 0x00
    unsigned int nKey;                      // 0x08
    Object_14083F070* pValue;               // 0x10
};
struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;                // +0x00
    UIntHashNode_14008B260** ppBuckets;             // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
struct BlzHashTable : UIntHashTable_14008B260
{
    void*& sub_0000000140842A40(const unsigned int& nKey);   // 0x0000000140842A40
};
extern void* g_0000000141DEA298;   // 0x0000000141DEA298


extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);   // 0x0000000141571240
#pragma intrinsic(memset)
unsigned int sub_00000001400DD590(const char* szText, unsigned int nHash);   // 0x00000001400DD590
static inline unsigned char ToLower_14083F070(unsigned char c)
{
    return (unsigned char)(c - 'A') <= 25 ? (unsigned char)(c + 0x20) : c;
}
__forceinline unsigned int HashText_14083F070(const char* szText)
{
    const unsigned char c = (unsigned char)*szText;
    if (c)
        return sub_00000001400DD590(szText + 1, (0x811C9DC5 ^ ToLower_14083F070(c)) * 0x1000193);
    return 0x811C9DC5;
}

// The table's value for the hash. The callee uses the one global table and not its object argument, which the original
// no longer sets; its value isn't known.
__forceinline void*& Slot(const unsigned int& nHash)
{
    return static_cast<BlzHashTable*>(nullptr)->sub_0000000140842A40(nHash);
}

// Makes the entry for a new path: one user for the table, another for whoever asked.
__forceinline Object_14083F070* Make(const unsigned int& nHash)
{
    void* p = sub_0000000140BC8000(&g_0000000141E4B140);
    memset(p, 0, sizeof(Object_14083F070));
    Object_14083F070* pObject = new (p) Object_14083F070;
    _InterlockedExchangeAdd(&pObject->nUsers.n, 1);
    Slot(nHash) = pObject;
    pObject->nHash = nHash;
    return pObject;
}

// 0x0000000140840520
__declspec(noalias) Acquired_14083F070 sub_0000000140840520(const char* pName)
{
    const unsigned int nHash = HashText_14083F070(pName);
    AcquireSRWLockExclusive(&g_0000000141DEA298);
    ObjectRef_14083F070 tObject(static_cast<Object_14083F070*>(Slot(nHash)));
    const bool bKnown = tObject.p != nullptr;
    if (!tObject.p)
        tObject.Set(Make(nHash));
    ReleaseSRWLockExclusive(&g_0000000141DEA298);
    return Acquired_14083F070{ tObject, bKnown };
}
