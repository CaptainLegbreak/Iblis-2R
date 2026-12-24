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

// A place in the class map's chains.
struct ClassIterator
{
    ClassNode* pNode;                       // 0x00
};

struct ClassMap
{
    unsigned int nBuckets;                  // 0x00
    ClassNode** ppBuckets;                  // 0x08

    ClassNode* FindNode(const char* szName) const
    {
        unsigned int nHash = sub_000000014077EBF0(szName);
        ClassIterator it;
        for (it.pNode = ppBuckets[nHash & (nBuckets - 1)]; it.pNode; it.pNode = it.pNode->pNext)
        {
            if (it.pNode->nHash == nHash && it.pNode->pName && (it.pNode->pName->GetText() == szName || strcmp(it.pNode->pName->GetText(), szName) == 0))
                break;
        }
        return it.pNode;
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
extern long long g_0000000141D1FF98;   // 0x0000000141D1FF98
extern long long g_0000000141D1FFA0;   // 0x0000000141D1FFA0

struct RefArray_140778900;
extern const char g_00000001416CE9D0[];   // 0x00000001416CE9D0
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900

// The registered class, as much of it as is used here.
struct Tracked
{
    const void* pVtbl;                      // 0x00
    void* aUnk08[2];                        // 0x08
    void* p18;                              // 0x18
    void* aUnk20[6];                        // 0x20
    void* p50;                              // 0x50
    void* aUnk58[2];                        // 0x58

    Tracked();   // 0x0000000140FC59D0
    ~Tracked()
    {
        pVtbl = g_00000001416CE9D0;
        sub_0000000140778900((RefArray_140778900*)&p50);
        pVtbl = g_0000000141668FC0;
        sub_000000014077BBD0((void*)&p18);
    }
};
void sub_000000014077DD30(void* pObject);   // 0x000000014077DD30
Node_14077DD30* sub_000000014077DED0();   // 0x000000014077DED0
void sub_000000014077DD30(void* pObject);   // 0x000000014077DD30
void* sub_0000000140FC54F0();   // 0x0000000140FC54F0
int sub_0000000140FC5530(void* pData);   // 0x0000000140FC5530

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

typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlignment, nFlags) : sub_0000000140771E50(nSize, nAlignment, nFlags);
}

extern unsigned int* g_0000000141D1FE88;   // 0x0000000141D1FE88
extern unsigned char g_0000000141D1FE90[256];   // 0x0000000141D1FE90
bool sub_0000000140FBF540();   // 0x0000000140FBF540
bool sub_0000000140FC3DD0();   // 0x0000000140FC3DD0

inline unsigned int ReverseBits(unsigned int n)
{
    n = ((n >> 1) & 0x55) | ((n & 0x55) << 1);
    n = ((n >> 2) & 0x33) | ((n & 0x33) << 2);
    n = ((n >> 4) & 0x0F) | ((n & 0x0F) << 4);
    return n;
}

inline bool RegisterTrackedClass()
{
    RegisteredClass* pInfo = RegisterClass("CAnimationClip", (const void*)sub_0000000140FC54F0, (const void*)sub_0000000140FC5530, 0x68);
    g_0000000141D1FF98 = (long long)pInfo;
    if (pInfo)
    {
        BeginTracking(pInfo);
        {
            Tracked tObject;
            g_0000000141D1FFA0 = (long long)sub_000000014077DED0();
            sub_000000014077DD30(&tObject);
        }
    }
    return g_0000000141D1FFA0 != 0;
}

// Builds the two tables of reversed bytes, then registers the curve classes. False when there is no memory.
// Neither parameter is read; the name kept in the third home slot shows that there are two.
// 0x0000000140FBC890
bool sub_0000000140FBC890(void* pUnusedFirst, void* pUnusedSecond)
{
    g_0000000141D1FE88 = (unsigned int*)AllocateObject(0x40C, 0x10);
    if (!g_0000000141D1FE88)
        return false;
    unsigned int* pTable = g_0000000141D1FE88;
    for (unsigned int i = 0; i < 256; ++i)
    {
        unsigned int n = ReverseBits(i);
        g_0000000141D1FE90[i] = n;
        pTable[i] = n << 15;
    }
    pTable[256] = pTable[0];
    pTable[257] = pTable[1];
    pTable[258] = pTable[2];
    sub_0000000140FBF540();
    sub_0000000140FC3DD0();
    RegisterTrackedClass();
    return true;
}
