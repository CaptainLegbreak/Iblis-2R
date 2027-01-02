// iblis: std:c++17
#include <intrin.h>

struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

// A text: where it is and its length.
struct String_140C2E2D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

// A path kept in a pool, counted by its users.
struct Shared_14011F490
{
    char aUnk0000[0x08];
    String_140C2E2D0 tText;                 // 0x0008
    char aUnk0018[0x4688 - 0x18];
    volatile long nRefCount;                // 0x4688
};
struct sub_0000000140B4D810_Object;
struct Object_14152CF50;
extern Object_14152CF50* g_0000000141D5F9C0;             // 0x0000000141D5F9C0
extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900
extern _RTL_SRWLOCK g_0000000141D5F998;                  // 0x0000000141D5F998
void sub_0000000140874E90(Shared_14011F490* pObject);    // 0x0000000140874E90
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0

struct PathRef_14089E5F0
{
    Shared_14011F490* pPath;

    __forceinline PathRef_14089E5F0(Shared_14011F490* p) : pPath(p)
    {
        if (pPath)
            _InterlockedIncrement(&pPath->nRefCount);
    }
    __forceinline ~PathRef_14089E5F0()
    {
        if (pPath && _InterlockedExchangeAdd(&pPath->nRefCount, -1) == 1)
        {
            sub_0000000140874E90(pPath);
            AcquireSRWLockExclusive(&g_0000000141D5F998);
            sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pPath));
            ReleaseSRWLockExclusive(&g_0000000141D5F998);
        }
    }
};

// The counts of a shared object.
struct RefCount_14089E5F0
{
    void* pVTable;                          // 0x00
    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C

    // Adds a user unless there are none left.
    __forceinline bool Acquire()
    {
        long nCount = nUses;
        while (nCount)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};
// An object with its counts; what a lookup gives back.
struct Value_1408A19D0;
struct ObjectRef_14089E5F0
{
    void* pObject;                          // 0x00
    RefCount_14089E5F0* pRef;               // 0x08

    __forceinline ObjectRef_14089E5F0() : pObject(nullptr), pRef(nullptr) {}
    // The same from a null pointer.
    __forceinline ObjectRef_14089E5F0(decltype(nullptr)) { pRef = nullptr; pObject = nullptr; }
    // Takes the object of a weak reference while it still has users; otherwise only the object is cleared.
    __forceinline ObjectRef_14089E5F0(void* p, RefCount_14089E5F0* r) : pObject(p), pRef(r)
    {
        if (pRef && !pRef->Acquire())
            pObject = nullptr;
    }
    ObjectRef_14089E5F0(const ObjectRef_14089E5F0& tOther);
};
struct WeakRef_14089E5F0
{
    void* pObject;                          // 0x00
    RefCount_14089E5F0* pRef;               // 0x08

    __forceinline ObjectRef_14089E5F0 Lock() const { return ObjectRef_14089E5F0(pObject, pRef); }
};

__declspec(noalias) unsigned long long sub_000000014005F960(unsigned long long pData, unsigned long long nSize);   // 0x000000014005F960
// iblis: differs the original was built knowing that this function only reads the text; noalias says the same, and only when the address isn't a pointer
struct Node_140C2E2D0;
Node_140C2E2D0** sub_0000000140064A60(unsigned long long nIndex, Node_140C2E2D0** ppBucket, const String_140C2E2D0* pKey);   // 0x0000000140064A60

// Objects by path.
struct Map_1408A19D0
{
    unsigned long long nBucketCount;        // 0x00
    Node_140C2E2D0** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline bool Contains(const String_140C2E2D0& tKey) const
    {
        Node_140C2E2D0** const ppList = ppBuckets;
        if (!ppList)
            return false;
        const unsigned long long nIndex = sub_000000014005F960((unsigned long long)tKey.pData, tKey.nSize) & (nBucketCount - 1);
        // The search never reads its first argument, and the original doesn't set it: its value there isn't known.
        return *sub_0000000140064A60(0, &ppList[nIndex], &tKey) != nullptr;
    }
};
WeakRef_14089E5F0* sub_00000001408A19D0(Map_1408A19D0* pMap, const String_140C2E2D0* pKey);   // 0x00000001408A19D0
// iblis: differs the value's two words are a weak reference here

// The maps by number.
struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                  // 0x00
    int nKey;                               // 0x08
};
inline unsigned long long Hash(long long key)
{
    unsigned long long h = key;
    h = (h ^ (h >> 33)) * 0xff51afd7ed558ccdull;
    h = (h ^ (h >> 33)) * 0xc4ceb9fe1a85ec53ull;
    return h ^ (h >> 33);
}
struct BlzIntHashTable
{
    unsigned long long nBucketCount;        // 0x00
    BlzIntHashNode** ppBuckets;             // 0x08
    unsigned long long nSize;               // 0x10
    float fMaxLoadFactor;                   // 0x18

    __forceinline bool Contains(const int& nKey) const
    {
        BlzIntHashNode** const ppList = ppBuckets;
        if (!ppList)
            return false;
        BlzIntHashNode** ppLink = &ppList[Hash(nKey) & (nBucketCount - 1)];
        while (BlzIntHashNode* const pNode = *ppLink)
        {
            if (nKey == pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        return *ppLink != nullptr;
    }
};
struct InnerTable_1408A16B0;
InnerTable_1408A16B0* sub_00000001408A16B0(BlzIntHashTable* self, const int* key);   // 0x00000001408A16B0

struct Request_14089E5F0
{
    char aUnk00[0x08];
    int nId;                                // 0x08
    char aUnk0C;
    bool bShared;                           // 0x0D
    char aUnk0E[0x0A];
    WeakRef_14089E5F0 tOwn;                 // 0x18
};
struct Owner_14089E5F0
{
    char aUnk000[0x170];
    BlzIntHashTable tByNumber;              // 0x170

    ObjectRef_14089E5F0 sub_000000014089E5F0(const Request_14089E5F0& tRequest);
};

// Gives the object a request stands for: its own, or the one shared under its number and the current path.
// 0x000000014089E5F0
ObjectRef_14089E5F0 Owner_14089E5F0::sub_000000014089E5F0(const Request_14089E5F0& tRequest)
{
    if (tRequest.bShared)
    {
        {
            const PathRef_14089E5F0 tPath((Shared_14011F490*)g_0000000141D5F9C0);
            if (!tPath.pPath)
                return ObjectRef_14089E5F0();
            if (tByNumber.Contains(tRequest.nId))
            {
                Map_1408A19D0* const pMap = (Map_1408A19D0*)sub_00000001408A16B0(&tByNumber, &tRequest.nId);
                if (!pMap->Contains(tPath.pPath->tText))
                    return ObjectRef_14089E5F0(nullptr);
                return sub_00000001408A19D0(pMap, &tPath.pPath->tText)->Lock();
            }
        }
        return ObjectRef_14089E5F0(nullptr);
    }
    return tRequest.tOwn.Lock();
}
