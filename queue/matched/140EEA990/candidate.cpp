extern "C" int __cdecl strcmp(const char* szFirst, const char* szSecond);
#pragma function(strcmp)

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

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
extern long long g_0000000141D1FC18;   // 0x0000000141D1FC18
extern long long g_0000000141D1FC00;   // 0x0000000141D1FC00

struct ClassInfo;
extern const char g_00000001416C4098[];   // 0x00000001416C4098
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);
void sub_000000014077DE40(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x000000014077DE40
ClassInfo* sub_0000000140EEAC10(char* pObject);   // 0x0000000140EEAC10
inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141D3AF88);
    bool bActive = g_0000000141CFAEF8 != nullptr;
    LeaveCriticalSection(&g_0000000141D3AF88);
    return bActive;
}

// The registered class, as much of it as is used here.
struct Tracked
{
    const void* pVtbl;                      // 0x00
    long volatile n08;                      // 0x08
    long volatile n0C;                      // 0x0C
    int n10;                                // 0x10
    short n14;                              // 0x14
    int n18;                                // 0x18
    void* aUnk20[3];                        // 0x20
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    void* aUnk50[3];                        // 0x50

    Tracked()
    {
        if (IsTrackerActive())
        {
            long long nKey = g_0000000141D1FC00;
            if (!nKey)
                nKey = (long long)sub_0000000140EEAC10((char*)this);
            sub_000000014077DE40(nullptr, (void*)nKey, (void*)g_0000000141D1FC18, this);
        }
        n08 = 0;
        n0C = 0;
        n10 = 0;
        n14 = 0;
        n18 = 0;
        p40 = nullptr;
        p48 = nullptr;
        p38 = nullptr;
        pVtbl = g_00000001416C4098;
    }
    ~Tracked()
    {
        pVtbl = g_0000000141668FC0;
        sub_000000014077BBD0((void*)&n18);
    }
};
void sub_000000014077DD30(void* pObject);   // 0x000000014077DD30
Node_14077DD30* sub_000000014077DED0();   // 0x000000014077DED0
void sub_000000014077DD30(void* pObject);   // 0x000000014077DD30
void* sub_0000000140EEABC0();   // 0x0000000140EEABC0
int sub_0000000140EEAC00(void* pData);   // 0x0000000140EEAC00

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
    g_0000000141D3AFB0 = pInfo;
    g_0000000141CFAEF8 = reinterpret_cast<Owner_14077DE40*>(&g_0000000141D3AF88);
    pInfo->bActive = true;
}

// Registers the class under its name and has the tracker record one object of it to learn its reference layout.
// 0x0000000140EEA990
bool sub_0000000140EEA990()
{
    RegisteredClass* pInfo = RegisterClass("CLayerCompileCacheField", (const void*)sub_0000000140EEABC0, (const void*)sub_0000000140EEAC00, 0x68);
    g_0000000141D1FC18 = (long long)pInfo;
    if (pInfo)
    {
        BeginTracking(pInfo);
        Tracked tObject;
        g_0000000141D1FC00 = (long long)sub_000000014077DED0();
        sub_000000014077DD30(&tObject);
    }
    return g_0000000141D1FC00 != 0;
}
