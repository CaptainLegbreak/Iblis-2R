extern "C" int __cdecl strcmp(const char* szFirst, const char* szSecond);
#pragma function(strcmp)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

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
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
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
extern long long g_0000000141D1FDC8;   // 0x0000000141D1FDC8
extern long long g_0000000141D1FDC0;   // 0x0000000141D1FDC0

struct Object_0000000140F1EC40;
extern void* g_00000001416C93A8[];   // 0x00000001416C93A8
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis);   // 0x0000000140F1EC40
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
long long sub_0000000140F18370(void* pObject);   // 0x0000000140F18370
inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// Registers the object with the tracker before anything of it is built.
struct Registered
{
    Registered()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FDC0;
            if (!nKey)
                nKey = sub_0000000140F18370(this);
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FDC8, this);
        }
    }
};

// The base object, built by its own constructor.
struct Object_140F1EB40
{
    const void* pVtbl;                      // 0x00
    void* aUnk08[2];                        // 0x08
    char aUnk18[0x130];                     // 0x18

    Object_140F1EB40(int nIndex);   // 0x0000000140F1EB40
};

extern int g_000000014253217C;   // 0x000000014253217C

// The registered class, as much of it as is used here.
struct Tracked : Registered, Object_140F1EB40
{
    Shared_00000001405A5060* p148;          // 0x148
    int n150;                               // 0x150
    int n154;                               // 0x154

    Tracked() : Object_140F1EB40(g_000000014253217C), p148(nullptr), n154(0)
    {
        pVtbl = g_00000001416C93A8;
    }
    ~Tracked()
    {
        pVtbl = g_00000001416C93A8;
        ReleaseShared(p148);
        sub_0000000140F1EC40((Object_0000000140F1EC40*)(void*)this);
    }
};
void sub_000000014077DD30(void* pObject);   // 0x000000014077DD30
Node_14077DD30* sub_000000014077DED0();   // 0x000000014077DED0
void sub_000000014077DD30(void* pObject);   // 0x000000014077DD30
void* sub_0000000140F18320();   // 0x0000000140F18320
int sub_0000000140F18360(void* pData);   // 0x0000000140F18360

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

// Registers the class under its name and has the tracker record one object of it to learn its reference layout.
// 0x0000000140F18090
bool sub_0000000140F18090()
{
    RegisteredClass* pInfo = RegisterClass("CParticleNodeSamplerData_Audio", (const void*)sub_0000000140F18320, (const void*)sub_0000000140F18360, 0x158);
    g_0000000141D1FDC8 = (long long)pInfo;
    if (pInfo)
    {
        BeginTracking(pInfo);
        Tracked tObject;
        g_0000000141D1FDC0 = (long long)sub_000000014077DED0();
        sub_000000014077DD30(&tObject);
    }
    return g_0000000141D1FDC0 != 0;
}
