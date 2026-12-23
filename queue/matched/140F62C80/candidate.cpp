#include <atomic>

extern "C" int __cdecl strcmp(const char* szFirst, const char* szSecond);
#pragma function(strcmp)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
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
extern long long g_0000000141E0ED88;   // 0x0000000141E0ED88
extern long long g_0000000141E0EDC0;   // 0x0000000141E0EDC0

extern const char g_00000001417B0DD0[];   // 0x00000001417B0DD0
extern const char g_00000001417560E8[];   // 0x00000001417560E8
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0

struct RefObject
{
    virtual void Slot0();
    virtual void Release();
    std::atomic<int> nRefs;                 // 0x08
};

inline void ReleaseObject(RefObject* pObject)
{
    if (pObject && pObject->nRefs-- == 1)
        pObject->Release();
}

// The registered class, as much of it as is used here.
struct Tracked
{
    const void* pVtbl;                      // 0x00
    void* aUnk08[2];                        // 0x08
    void* p18;                              // 0x18
    void* aUnk20[6];                        // 0x20
    Shared_0000000140614050* p50;           // 0x50
    void* aUnk58[1];                        // 0x58
    RefObject* p60;                         // 0x60
    void* aUnk68[1];                        // 0x68

    Tracked();   // 0x0000000140F65B50
    ~Tracked()
    {
        pVtbl = g_00000001417B0DD0;
        ReleaseObject(p60);
        ReleaseShared(p50);
        pVtbl = g_00000001417560E8;
        sub_00000001407ECCF0((void*)&p18);
    }
};
void sub_00000001407EEE50(void* pObject);   // 0x00000001407EEE50
Node_1407EEE50* sub_00000001407EEFF0();   // 0x00000001407EEFF0
void sub_00000001407EEE50(void* pObject);   // 0x00000001407EEE50
void* sub_0000000140F62EC0();   // 0x0000000140F62EC0
int sub_0000000140F62F00(void* pData);   // 0x0000000140F62F00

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

// Registers the class under its name and has the tracker record one object of it to learn its reference layout.
// 0x0000000140F62C80
bool sub_0000000140F62C80()
{
    RegisteredClass* pInfo = RegisterClass("CParticleNodePinAbstract", (const void*)sub_0000000140F62EC0, (const void*)sub_0000000140F62F00, 0x70);
    g_0000000141E0ED88 = (long long)pInfo;
    if (pInfo)
    {
        BeginTracking(pInfo);
        Tracked tObject;
        g_0000000141E0EDC0 = (long long)sub_00000001407EEFF0();
        sub_00000001407EEE50(&tObject);
    }
    return g_0000000141E0EDC0 != 0;
}
