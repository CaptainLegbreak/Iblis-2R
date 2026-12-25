#include <iso646.h>
#include <atomic>

// RapidJSON (MIT), as much of it as this function uses.
struct JsonValue
{
    union { int nInt; unsigned int nSize; unsigned long long nData; };   // 0x00
    unsigned short an08[3];                 // 0x08
    unsigned short nFlags;                  // 0x0E

    __forceinline JsonValue* Begin() const { return reinterpret_cast<JsonValue*>(*reinterpret_cast<const unsigned long long*>(an08) & 0xFFFFFFFFFFFFull); }
    __forceinline JsonValue* End() const { return Begin() + nSize; }
};
struct JsonMember
{
    JsonValue name;                         // 0x00
    JsonValue value;                        // 0x10
};
struct JsonObject
{
    unsigned int nSize;                     // 0x00
    unsigned int nCapacity;                 // 0x04
    unsigned long long nMembers;            // 0x08
};
// RapidJSON's stream over a buffer, and the one that skips a UTF-8 byte order mark on top of it.
struct MemoryStream
{
    const char* pSource;                    // 0x00
    const char* pBegin;                     // 0x08
    const char* pEnd;                       // 0x10
    unsigned long long nSize;               // 0x18

    MemoryStream(const char* p, unsigned long long n) : pSource(p), pBegin(p), pEnd(p + n), nSize(n) {}
    char Peek() const { return pSource == pEnd ? '\0' : *pSource; }
    char Take() { return pSource == pEnd ? '\0' : *pSource++; }
};
struct EncodedInputStream
{
    MemoryStream& tStream;                  // 0x00

    EncodedInputStream(MemoryStream& t) : tStream(t)
    {
        if (static_cast<unsigned char>(tStream.Peek()) == 0xEF)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBB)
            tStream.Take();
        if (static_cast<unsigned char>(tStream.Peek()) == 0xBF)
            tStream.Take();
    }
};
struct Member_0000000140064AF0
{
    ~Member_0000000140064AF0();   // 0x0000000140064AF0

    char aData[0x30];
};
struct Document_140758270
{
    JsonValue tRoot;                        // 0x00
    char aUnk10[0x10];                      // 0x10
    Member_0000000140064AF0 tStack;         // 0x20
    int nParseError;                        // 0x50
    unsigned long long nErrorOffset;        // 0x58

    Document_140758270();   // 0x0000000140063E90
    __forceinline ~Document_140758270() { Clear(); }
    void Clear();   // 0x0000000140064970
    Document_140758270& ParseStream(EncodedInputStream& tInput);   // 0x0000000140758270
    __forceinline bool HasParseError() const { return nParseError != 0; }
};
// Parses a text, with or without a UTF-8 byte order mark.
static __forceinline void Parse(Document_140758270& tDocument, const char* pData, unsigned long long nSize)
{
    MemoryStream tMemory(pData, nSize);
    EncodedInputStream tInput(tMemory);
    tDocument.ParseStream(tInput);
}

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nValue, long nExpected);
#pragma intrinsic(_InterlockedCompareExchange)

class RefCount_140066540
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C

    // Takes a reference if any are left.
    __forceinline bool IncrefNz()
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
template <class T> struct SharedPtr
{
    T* pObject;                             // 0x00
    RefCount_140066540* pRefCount;          // 0x08

    __forceinline SharedPtr(const SharedPtr& t) : pObject(t.pObject), pRefCount(t.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    __forceinline ~SharedPtr()
    {
        RefCount_140066540* const p = pRefCount;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            const long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};

struct Registry_14050DC70
{
    unsigned int create();   // 0x000000014050DC70
    // iblis: differs entt's registry, as much of it as this function uses

    char aUnk00[0x68];
};
struct Scene_140588770
{
    char aUnk00[8];
    Registry_14050DC70 tRegistry;           // 0x008
    void* pOwner;                           // 0x070
    char aUnk78[0xB0];
    std::atomic<bool> bLoaded;              // 0x128
};
void sub_0000000140674FD0(Registry_14050DC70* pRegistry, const JsonValue* pRoot, void* pOwner);   // 0x0000000140674FD0
void sub_0000000140692510(Scene_140588770* pScene, const JsonValue* pRoot);   // 0x0000000140692510

unsigned int sub_00000001400C5D90(const char* szText, unsigned int nHash);   // 0x00000001400C5D90
static __forceinline unsigned int HashName(const char* szText)
{
    unsigned int nHash = 0x811C9DC5;
    if (*szText)
        nHash = sub_00000001400C5D90(szText + 1, ((unsigned char)((unsigned char)(*szText - 'A') <= 25 ? *szText + 32 : *szText) ^ nHash) * 0x1000193);
    return nHash;
}
// A prefab: its number and the scenes that use it.
struct Prefab_1407D5A10
{
    unsigned int nId;                       // 0x00
    char aUnk04[4];
    char aUsers[0x10];                      // 0x08
};
// A shared object found by its number in a locked hash map; the reference is empty when there is none.
#include <atomic>
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);
extern char g_0000000141CFB090[];   // 0x0000000141CFB090
struct Object_1407CF2F0
{
    char aUnk00[0xE38];                     // 0x00
    std::atomic<int> nUsers;                // 0xE38
};
struct Ref_1407CF2F0
{
    Object_1407CF2F0* p;
    Ref_1407CF2F0() : p(nullptr) {}
    Ref_1407CF2F0(Object_1407CF2F0* pObject) : p(pObject)
    {
        if (p)
            p->nUsers.fetch_add(1);
    }
};
struct Node_1407CF2F0
{
    Node_1407CF2F0* pNext;                  // 0x00
    unsigned int nKey;                      // 0x08
    Object_1407CF2F0* pValue;               // 0x10
};
struct BlzHashTable
{
    unsigned long long nBuckets;            // 0x00
    Node_1407CF2F0** ppBuckets;             // 0x08
    static unsigned long long Hash(unsigned long long k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }
    Node_1407CF2F0* Find(unsigned int nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_1407CF2F0** ppNode = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1407CF2F0* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        return *ppNode;
    }
};
extern BlzHashTable g_0000000141C1C3D0;   // 0x0000000141C1C3D0
struct Guard_1407CF2F0
{
    Guard_1407CF2F0() { AcquireSRWLockExclusive(g_0000000141CFB090); }
    ~Guard_1407CF2F0() { ReleaseSRWLockExclusive(g_0000000141CFB090); }
};
// 0x00000001407CF2F0
static __declspec(noinline) Ref_1407CF2F0 sub_00000001407CF2F0(unsigned int nId)
{
    Guard_1407CF2F0 tGuard;
    if (Node_1407CF2F0* pNode = g_0000000141C1C3D0.Find(nId))
        return Ref_1407CF2F0(pNode->pValue);
    return Ref_1407CF2F0();
}
struct Item_140533080
{
    unsigned int n00;                       // 0x00
    unsigned long long nOffset;             // 0x08
    unsigned long long nSize;               // 0x10
};
struct Vector_140533080
{
    Item_140533080* sub_0000000140533080(const unsigned int& nKey);   // 0x0000000140533080
};
struct Pack_140532520
{
    unsigned int nId;                       // 0x00
    char aUnk04[0xC4];
    Vector_140533080 tItems;                // 0xC8
};
Pack_140532520* sub_0000000140532520(void* pUnused, const unsigned int& nKey);   // 0x0000000140532520

struct File_1407D5A10
{
    char aUnk00[8];
    const char* pData;                      // 0x08
};
void sub_00000001407CEBA0(unsigned int nEntity, SharedPtr<File_1407D5A10> tFile, void* pUsers);   // 0x00000001407CEBA0
void sub_00000001407CFAC0(unsigned int nId);   // 0x00000001407CFAC0

struct Request_1407D5A10
{
    const char* szName;                     // 0x000
    char aUnk008[0x100];
    SharedPtr<Scene_140588770> tScene;      // 0x108
    unsigned int nKey;                      // 0x118
};

static __forceinline void Load(SharedPtr<Scene_140588770> tScene, const char* pData, unsigned long long nSize, const char* const& szName)
{
    Document_140758270 tDocument;
    Parse(tDocument, pData, nSize);
    if (!tDocument.HasParseError())
    {
        sub_0000000140674FD0(&tScene.pObject->tRegistry, &tDocument.tRoot, (void*)szName);
        sub_0000000140692510(tScene.pObject, &tDocument.tRoot);
    }
    else
        tScene.pObject->tRegistry.create();
    tScene.pObject->bLoaded = true;
}

// Fills a prefab's scene from its part of a pack file, then tells the scenes that use the prefab.
// 0x00000001407D5A10
void sub_00000001407D5A10(Request_1407D5A10* pThis, const SharedPtr<File_1407D5A10>& tFile)
{
    Ref_1407CF2F0 tPrefab = sub_00000001407CF2F0(HashName(pThis->szName));
    Prefab_1407D5A10* const pPrefab = (*(Prefab_1407D5A10**)&tPrefab);
    void* const pUsers = pPrefab->aUsers;
    if (!(*(Prefab_1407D5A10**)&tPrefab))
        return;
    if (!pThis->tScene.pObject->bLoaded)
    {
        Pack_140532520* const pPack = sub_0000000140532520(nullptr, (*(Prefab_1407D5A10**)&tPrefab)->nId);
        pPack->nId = pPrefab->nId;
        Item_140533080* const pItem = pPack->tItems.sub_0000000140533080(pThis->nKey);
        pItem->n00 = pThis->nKey;
        const char* const pData = tFile.pObject->pData + pItem->nOffset;
        const unsigned long long nSize = pItem->nSize;
        Load(pThis->tScene, pData, nSize, pThis->szName);
    }
    sub_00000001407CEBA0(pThis->nKey, tFile, pUsers);
    sub_00000001407CFAC0(pPrefab->nId);
}

