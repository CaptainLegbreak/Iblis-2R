// iblis: std:c++17
// non-original: the cache's vtable pointer and header counts are volatile to keep the order of their stores.
#include <new>
#include <atomic>
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
extern "C" int __cdecl strcmp(const char* szFirst, const char* szSecond);
#pragma function(strcmp)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

inline void ReleaseShared(Shared_00000001405A5060* pShared)
{
    if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

// A shared text: its characters follow the header, or sit elsewhere when the length's top bit is set.
struct SharedText : Shared_00000001405A5060
{
    int nLength;                            // 0x10
    char aUnk14[0xC];                       // 0x14
    union                                   // 0x20
    {
        const char* pFar;
        char aNear[1];
    };

    const char* GetText() const { return nLength < 0 ? pFar : aNear; }
};

// A reference made from a name.
struct NameRef_00000001405A4F80
{
    Shared_00000001405A5060* pShared;
    NameRef_00000001405A4F80(const char* szName);   // 0x00000001405A4F80
};

struct ClassArray
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    ClassArray() : pData(nullptr), nSize(0), nCapacity(0) {}
};

struct Owner_14077E540;
void sub_000000014077E540(Owner_14077E540* pThis);   // 0x000000014077E540

// What the class registry keeps for a class: how to make one, its name and its size.
struct RegisteredClass
{
    const void* pfnCreate;                  // 0x00
    const void* pfnConstruct;               // 0x08
    ClassArray tFirst;                      // 0x10
    ClassArray tSecond;                     // 0x20
    NameRef_00000001405A4F80 tName;         // 0x30
    int nSize;                              // 0x38
    void* p40;                              // 0x40
    bool bActive;                           // 0x48

    RegisteredClass(const char* szName, const void* pfnCreateIn, const void* pfnConstructIn, int nSizeIn)
        : pfnCreate(pfnCreateIn), pfnConstruct(pfnConstructIn), tName(szName), nSize(nSizeIn), p40(nullptr), bActive(false) {}
    ~RegisteredClass() { sub_000000014077E540((Owner_14077E540*)this); }
};

struct ClassNode
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
    long volatile n0C;                      // 0x0C
    ClassNode* pNext;                       // 0x10
    void* p18;                              // 0x18
    SharedText* pName;                      // 0x20
    unsigned int nHash;                     // 0x28
    RegisteredClass tInfo;                        // 0x30

    RegisteredClass* GetInfo() { return &tInfo; }
};

unsigned int sub_000000014077EBF0(const char* pText);   // 0x000000014077EBF0

struct ClassMap
{
    unsigned int nBuckets;                  // 0x00
    ClassNode** ppBuckets;                  // 0x08

    ClassNode* FindNode(const char* szName) const
    {
        unsigned int nHash = sub_000000014077EBF0(szName);
        ClassNode* pNode = ppBuckets[nHash & (nBuckets - 1)];
        for (; pNode; pNode = pNode->pNext)
        {
            if (pNode->nHash == nHash && pNode->pName && (pNode->pName->GetText() == szName || strcmp(pNode->pName->GetText(), szName) == 0))
                break;
        }
        return pNode;
    }
};
extern ClassMap* g_0000000141CFAF30;   // 0x0000000141CFAF30

RegisteredClass* sub_000000014077EA80(ClassMap* pMap, const char* const& szName, const RegisteredClass& tInfo);   // 0x000000014077EA80
// iblis: differs 0x14077E8C0 hands the name and the class on without naming them

struct Owner_14077DE40;
struct Node_14077DD30;
extern Owner_14077DE40* g_0000000141CFAEF8;   // 0x0000000141CFAEF8
extern CRITICAL_SECTION g_0000000141D3AF88;   // 0x0000000141D3AF88
extern void* g_0000000141D3AFB0;   // 0x0000000141D3AFB0
extern long long g_0000000141CF8E38;   // 0x0000000141CF8E38
extern long long g_0000000141CF8E40;   // 0x0000000141CF8E40

struct Object_140778060
{
    void* aFields[0x18];

    Object_140778060();   // 0x0000000140778060
    __forceinline ~Object_140778060();
};
struct Object_1407778E0;
void sub_00000001407778E0(Object_1407778E0* pThis);   // 0x00000001407778E0
inline Object_140778060::~Object_140778060() { sub_00000001407778E0((Object_1407778E0*)this); }
void* sub_0000000140777AE0();   // 0x0000000140777AE0
int sub_0000000140777B20(void* pData);   // 0x0000000140777B20
Node_14077DD30* sub_000000014077DED0();   // 0x000000014077DED0
void sub_000000014077DD30(void* pObject);   // 0x000000014077DD30

// Adds a class to the registry; null when its name is there already.
inline RegisteredClass* RegisterClass(const char* szName, const void* pfnCreate, const void* pfnConstruct, int nSize)
{
    const char* szText = szName;
    ClassNode* pNode = g_0000000141CFAF30->FindNode(szName);
    if (pNode && pNode->GetInfo())
        return nullptr;
    return sub_000000014077EA80(g_0000000141CFAF30, szName, RegisteredClass(szText, pfnCreate, pfnConstruct, nSize));
}

inline void BeginTracking(RegisteredClass* pInfo)
{
    EnterCriticalSection(&g_0000000141D3AF88);
    g_0000000141CFAEF8 = reinterpret_cast<Owner_14077DE40*>(&g_0000000141D3AF88);
    g_0000000141D3AFB0 = pInfo;
    pInfo->bActive = true;
}

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

inline void* AllocateMemory(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141CF8060)
        return g_0000000141CF8060(nSize, nAlign, 0);
    return sub_0000000140771E50(nSize, nAlign, 0);
}

// A growing table: its elements, and how many there are and may be.
struct Array_140773200
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nUnknown0C;                // 0x0C

    Array_140773200(unsigned int nCount);   // 0x0000000140773200
};
struct Table_140776500 : Array_140773200
{
    __forceinline Table_140776500(unsigned int nSize) : Array_140773200(nSize) {}
};
struct Pair_140776500
{
    void* p00;
    void* p08;

    Pair_140776500() : p00(nullptr), p08(nullptr) {}
};
extern Table_140776500* g_0000000141CF8038;   // 0x0000000141CF8038
extern Pair_140776500* g_0000000141CF8040;   // 0x0000000141CF8040
extern Pair_140776500* g_0000000141CF8048;   // 0x0000000141CF8048
extern char g_0000000141CF8E80[0x2000];   // 0x0000000141CF8E80

struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00

    SharedRef_00000001405A5060() {}
    SharedRef_00000001405A5060(const SharedRef_00000001405A5060& t) : pShared(t.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~SharedRef_00000001405A5060() { ReleaseShared(pShared); }
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pString, const char* pText);   // 0x00000001407737E0

struct Name_140776500 : SharedRef_00000001405A5060
{
    __forceinline Name_140776500(const char* szName)
    {
        pShared = nullptr;
        if (szName && *szName)
        {
            SharedRef_00000001405A5060 tFound;
            SharedRef_00000001405A5060* pFound = (SharedRef_00000001405A5060*)sub_00000001407737E0((String_1407737E0*)&tFound, szName);
            Shared_00000001405A5060* pOld = pShared;
            pShared = pFound->pShared;
            pFound->pShared = pOld;
            sub_00000001405AD780(pFound, nullptr);
        }
    }
};

extern const char g_0000000141668698[];   // 0x0000000141668698
// The derived class has a table of its own in the source; the linker folded the two into one.
extern const char g_0000000141668698_Derived[];   // 0x0000000141668698
struct Counted_140776500
{
    const void* volatile pVtbl;             // 0x00
    long volatile nRefs;                    // 0x08
    long volatile n0C;                      // 0x0C

    __forceinline Counted_140776500() : nRefs(0), n0C(0) { pVtbl = g_0000000141668698; }
};
struct BlobCacheBase : Counted_140776500
{
    SharedRef_00000001405A5060 tName;       // 0x10
    void* pBuffer;                          // 0x18
    void* p20;                              // 0x20

    __forceinline BlobCacheBase(Name_140776500 t) : tName(t), pBuffer(nullptr), p20(nullptr) {}
};
// The cache of compiled shaders, kept under a name.
struct BlobCache : BlobCacheBase
{
    __forceinline BlobCache(const char* szName) : BlobCacheBase(Name_140776500(szName)) { pVtbl = g_0000000141668698_Derived; }
};

class RefObject_000000014152BA30;
extern RefObject_000000014152BA30* g_0000000141D3AF50;   // 0x0000000141D3AF50
RefObject_000000014152BA30** sub_0000000140776AA0(void* pUnused, RefObject_000000014152BA30* pObject);   // 0x0000000140776AA0
struct Ref_140779AA0 { Shared_00000001405A5060* pShared; };
void sub_0000000140779AA0(Ref_140779AA0* pRef);   // 0x0000000140779AA0
bool sub_0000000140778400();   // 0x0000000140778400

inline void RegisterBlobCache()
{
    RegisteredClass* pInfo = RegisterClass("CCompilerBlobCache", (const void*)sub_0000000140777AE0, (const void*)sub_0000000140777B20, 0xC0);
    g_0000000141CF8E38 = (long long)pInfo;
    if (pInfo)
    {
        BeginTracking(pInfo);
        Object_140778060 tObject;
        g_0000000141CF8E40 = (long long)sub_000000014077DED0();
        sub_000000014077DD30(&tObject);
    }
}

// The two parameters are inferred: nothing reads them, but the image leaves the first two home slots to saved registers.
// Sets the shader compiler's library up: its allocation tables, its classes and the cache of its compiled blobs.
// 0x0000000140776500
bool sub_0000000140776500(int nA, int nB)
{
    memset(g_0000000141CF8E80, 0, 0x2000);
    void* p = AllocateMemory(sizeof(Table_140776500), 8);
    g_0000000141CF8038 = p ? new (p) Table_140776500(0x1000) : nullptr;
    p = AllocateMemory(sizeof(Pair_140776500), 8);
    g_0000000141CF8040 = p ? new (p) Pair_140776500() : nullptr;
    p = AllocateMemory(sizeof(Pair_140776500), 8);
    g_0000000141CF8048 = p ? new (p) Pair_140776500() : nullptr;
    if (!g_0000000141CF8038 || !g_0000000141CF8040)
        return false;
    RegisterBlobCache();
    sub_0000000140778400();
    p = AllocateMemory(sizeof(BlobCache), 8);
    sub_0000000140776AA0(&g_0000000141D3AF50, (RefObject_000000014152BA30*)(p ? new (p) BlobCache("pk_compiler") : nullptr));
    if (!g_0000000141D3AF50)
        return false;
    Ref_140779AA0 tRef;
    tRef.pShared = reinterpret_cast<Shared_00000001405A5060*>(g_0000000141D3AF50);
    _InterlockedIncrement(&tRef.pShared->nRefs);
    sub_0000000140779AA0(&tRef);
    return true;
}
