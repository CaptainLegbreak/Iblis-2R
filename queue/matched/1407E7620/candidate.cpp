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

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

inline void ReleaseShared(Shared_0000000140614050* pShared)
{
    if (pShared && (*(std::atomic<int>*)&pShared->nRefs)-- == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(pShared, 0);
        else
            sub_00000001407E3030(pShared, 0);
    }
}

// A shared text: its characters follow the header, or sit elsewhere when the length's top bit is set.
struct SharedText : Shared_0000000140614050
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
struct NameRef_0000000140613F70
{
    Shared_0000000140614050* pShared;
    NameRef_0000000140613F70(const char* szName);   // 0x0000000140613F70
};

struct ClassArray
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    ClassArray() : pData(nullptr), nSize(0), nCapacity(0) {}
};

struct Owner_1407EF660;
void sub_00000001407EF660(Owner_1407EF660* pThis);   // 0x00000001407EF660

// What the class registry keeps for a class: how to make one, its name and its size.
struct RegisteredClass
{
    const void* pfnCreate;                  // 0x00
    const void* pfnConstruct;               // 0x08
    ClassArray tFirst;                      // 0x10
    ClassArray tSecond;                     // 0x20
    NameRef_0000000140613F70 tName;         // 0x30
    int nSize;                              // 0x38
    void* p40;                              // 0x40
    bool bActive;                           // 0x48

    RegisteredClass(const char* szName, const void* pfnCreateIn, const void* pfnConstructIn, int nSizeIn)
        : pfnCreate(pfnCreateIn), pfnConstruct(pfnConstructIn), tName(szName), nSize(nSizeIn), p40(nullptr), bActive(false) {}
    ~RegisteredClass() { sub_00000001407EF660((Owner_1407EF660*)this); }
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

unsigned int sub_00000001407EFD10(const char* pText);   // 0x00000001407EFD10

struct ClassMap
{
    unsigned int nBuckets;                  // 0x00
    ClassNode** ppBuckets;                  // 0x08

    ClassNode* FindNode(const char* szName) const
    {
        unsigned int nHash = sub_00000001407EFD10(szName);
        ClassNode* pNode = ppBuckets[nHash & (nBuckets - 1)];
        for (; pNode; pNode = pNode->pNext)
        {
            if (pNode->nHash == nHash && pNode->pName && (pNode->pName->GetText() == szName || strcmp(pNode->pName->GetText(), szName) == 0))
                break;
        }
        return pNode;
    }
};
extern void* g_0000000141DEA130;   // 0x0000000141DEA130
// iblis: differs the class map 0x1407EF9E0 hands on as a plain pointer

RegisteredClass* sub_00000001407EFBA0(ClassMap* pMap, const char* const& szName, const RegisteredClass& tInfo);   // 0x00000001407EFBA0
// iblis: differs 0x1407EF9E0 hands the name and the class on without naming them

struct Owner_1407EEF60;
struct Node_1407EEE50;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern void* g_0000000141E2A260;   // 0x0000000141E2A260
extern long long g_0000000141DE8050;   // 0x0000000141DE8050
extern long long g_0000000141DE8058;   // 0x0000000141DE8058

struct Object_1407E9180
{
    void* aFields[0x18];

    Object_1407E9180();   // 0x00000001407E9180
    __forceinline ~Object_1407E9180();
};
struct Object_1407E8A00;
void sub_00000001407E8A00(Object_1407E8A00* pThis);   // 0x00000001407E8A00
inline Object_1407E9180::~Object_1407E9180() { sub_00000001407E8A00((Object_1407E8A00*)this); }
void* sub_00000001407E8C00();   // 0x00000001407E8C00
int sub_00000001407E8C40(void* pData);   // 0x00000001407E8C40
Node_1407EEE50* sub_00000001407EEFF0();   // 0x00000001407EEFF0
void sub_00000001407EEE50(void* pObject);   // 0x00000001407EEE50

// Adds a class to the registry; null when its name is there already.
inline RegisteredClass* RegisterClass(const char* szName, const void* pfnCreate, const void* pfnConstruct, int nSize)
{
    const char* szText = szName;
    ClassNode* pNode = ((ClassMap*)g_0000000141DEA130)->FindNode(szName);
    if (pNode && pNode->GetInfo())
        return nullptr;
    return sub_00000001407EFBA0((ClassMap*)g_0000000141DEA130, szName, RegisteredClass(szText, pfnCreate, pfnConstruct, nSize));
}

inline void BeginTracking(RegisteredClass* pInfo)
{
    EnterCriticalSection(&g_0000000141E2A238);
    g_0000000141DEA108 = reinterpret_cast<Owner_1407EEF60*>(&g_0000000141E2A238);
    g_0000000141E2A260 = pInfo;
    pInfo->bActive = true;
}

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

inline void* AllocateMemory(unsigned long long nSize, unsigned long long nAlign)
{
    if (g_0000000141DE7268)
        return g_0000000141DE7268(nSize, nAlign, 0);
    return sub_00000001407E2F70(nSize, nAlign, 0);
}

// A growing table: its elements, and how many there are and may be.
struct Array_1407E4320
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nUnknown0C;                // 0x0C

    Array_1407E4320(unsigned int nCount);   // 0x00000001407E4320
};
struct Table_1407E7620 : Array_1407E4320
{
    __forceinline Table_1407E7620(unsigned int nSize) : Array_1407E4320(nSize) {}
};
struct Pair_1407E7620
{
    void* p00;
    void* p08;

    Pair_1407E7620() : p00(nullptr), p08(nullptr) {}
};
extern Table_1407E7620* g_0000000141DE7250;   // 0x0000000141DE7250
extern Pair_1407E7620* g_0000000141DE7248;   // 0x0000000141DE7248
extern Pair_1407E7620* g_0000000141DE7258;   // 0x0000000141DE7258
extern char g_0000000141DE8080[0x2000];   // 0x0000000141DE8080

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00

    SharedRef_0000000140614050() {}
    SharedRef_0000000140614050(const SharedRef_0000000140614050& t) : pShared(t.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
    ~SharedRef_0000000140614050() { ReleaseShared(pShared); }
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900

struct Name_1407E7620 : SharedRef_0000000140614050
{
    __forceinline Name_1407E7620(const char* szName)
    {
        pShared = nullptr;
        if (szName && *szName)
        {
            SharedRef_0000000140614050 tFound;
            SharedRef_0000000140614050* pFound = (SharedRef_0000000140614050*)sub_00000001407E4900((String_1407E4900*)&tFound, szName);
            Shared_0000000140614050* pOld = pShared;
            pShared = pFound->pShared;
            pFound->pShared = pOld;
            sub_000000014061D0E0(pFound, nullptr);
        }
    }
};

extern const char g_00000001417557C8[];   // 0x00000001417557C8
// The derived class has a table of its own in the source; the linker folded the two into one.
extern const char g_00000001417557C8_Derived[];   // 0x00000001417557C8
struct Counted_1407E7620
{
    const void* volatile pVtbl;             // 0x00
    long volatile nRefs;                    // 0x08
    long volatile n0C;                      // 0x0C

    __forceinline Counted_1407E7620() : nRefs(0), n0C(0) { pVtbl = g_00000001417557C8; }
};
struct BlobCacheBase : Counted_1407E7620
{
    SharedRef_0000000140614050 tName;       // 0x10
    void* pBuffer;                          // 0x18
    void* p20;                              // 0x20

    __forceinline BlobCacheBase(Name_1407E7620 t) : tName(t), pBuffer(nullptr), p20(nullptr) {}
};
// The cache of compiled shaders, kept under a name.
struct BlobCache : BlobCacheBase
{
    __forceinline BlobCache(const char* szName) : BlobCacheBase(Name_1407E7620(szName)) { pVtbl = g_00000001417557C8_Derived; }
};

class RefObject_00000001415BA1D0;
extern RefObject_00000001415BA1D0* g_0000000141E2A200;   // 0x0000000141E2A200
RefObject_00000001415BA1D0** sub_00000001407E7BC0(void* pUnused, RefObject_00000001415BA1D0* pObject);   // 0x00000001407E7BC0
struct Ref_1407EABC0 { Shared_0000000140614050* pShared; };
void sub_00000001407EABC0(Ref_1407EABC0* pRef);   // 0x00000001407EABC0
bool sub_00000001407E9520();   // 0x00000001407E9520

inline void RegisterBlobCache()
{
    RegisteredClass* pInfo = RegisterClass("CCompilerBlobCache", (const void*)sub_00000001407E8C00, (const void*)sub_00000001407E8C40, 0xC0);
    g_0000000141DE8050 = (long long)pInfo;
    if (pInfo)
    {
        BeginTracking(pInfo);
        Object_1407E9180 tObject;
        g_0000000141DE8058 = (long long)sub_00000001407EEFF0();
        sub_00000001407EEE50(&tObject);
    }
}

// The two parameters are inferred: nothing reads them, but the image leaves the first two home slots to saved registers.
// Sets the shader compiler's library up: its allocation tables, its classes and the cache of its compiled blobs.
// 0x00000001407E7620
bool sub_00000001407E7620(int nA, int nB)
{
    memset(g_0000000141DE8080, 0, 0x2000);
    void* p = AllocateMemory(sizeof(Table_1407E7620), 8);
    g_0000000141DE7250 = p ? new (p) Table_1407E7620(0x1000) : nullptr;
    p = AllocateMemory(sizeof(Pair_1407E7620), 8);
    g_0000000141DE7248 = p ? new (p) Pair_1407E7620() : nullptr;
    p = AllocateMemory(sizeof(Pair_1407E7620), 8);
    g_0000000141DE7258 = p ? new (p) Pair_1407E7620() : nullptr;
    if (!g_0000000141DE7250 || !g_0000000141DE7248)
        return false;
    RegisterBlobCache();
    sub_00000001407E9520();
    p = AllocateMemory(sizeof(BlobCache), 8);
    sub_00000001407E7BC0(&g_0000000141E2A200, (RefObject_00000001415BA1D0*)(p ? new (p) BlobCache("pk_compiler") : nullptr));
    if (!g_0000000141E2A200)
        return false;
    Ref_1407EABC0 tRef;
    tRef.pShared = reinterpret_cast<Shared_0000000140614050*>(g_0000000141E2A200);
    _InterlockedIncrement(&tRef.pShared->nRefs);
    sub_00000001407EABC0(&tRef);
    return true;
}
