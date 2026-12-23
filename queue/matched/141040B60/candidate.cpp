extern "C" int __cdecl strcmp(const char* szFirst, const char* szSecond);
#pragma function(strcmp)

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};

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
        unsigned int nHash = sub_00000001407EFD10(szName);
        ClassIterator it;
        for (it.pNode = ppBuckets[nHash & (nBuckets - 1)]; it.pNode; it.pNode = it.pNode->pNext)
        {
            if (it.pNode->nHash == nHash && it.pNode->pName && (it.pNode->pName->GetText() == szName || strcmp(it.pNode->pName->GetText(), szName) == 0))
                break;
        }
        return it.pNode;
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
extern long long g_0000000141E0F1C8;   // 0x0000000141E0F1C8
extern long long g_0000000141E0F1D8;   // 0x0000000141E0F1D8

struct RefArray_1407E9A20;
extern const char g_00000001417BC040[];   // 0x00000001417BC040
extern const char g_00000001417560E8[];   // 0x00000001417560E8
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20

// The registered class, as much of it as is used here.
struct Tracked
{
    const void* pVtbl;                      // 0x00
    void* aUnk08[2];                        // 0x08
    void* p18;                              // 0x18
    void* aUnk20[6];                        // 0x20
    void* p50;                              // 0x50
    void* aUnk58[2];                        // 0x58

    Tracked();   // 0x0000000141049CA0
    ~Tracked()
    {
        pVtbl = g_00000001417BC040;
        sub_00000001407E9A20((RefArray_1407E9A20*)&p50);
        pVtbl = g_00000001417560E8;
        sub_00000001407ECCF0((void*)&p18);
    }
};
void sub_00000001407EEE50(void* pObject);   // 0x00000001407EEE50
Node_1407EEE50* sub_00000001407EEFF0();   // 0x00000001407EEFF0
void sub_00000001407EEE50(void* pObject);   // 0x00000001407EEE50
void* sub_00000001410497C0();   // 0x00000001410497C0
int sub_0000000141049800(void* pData);   // 0x0000000141049800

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
    g_0000000141E2A260 = pInfo;
    g_0000000141DEA108 = reinterpret_cast<Owner_1407EEF60*>(&g_0000000141E2A238);
    pInfo->bActive = true;
}

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlignment, nFlags) : sub_00000001407E2F70(nSize, nAlignment, nFlags);
}

extern unsigned int* g_0000000141E0F0B8;   // 0x0000000141E0F0B8
extern unsigned char g_0000000141E0F0C0[256];   // 0x0000000141E0F0C0
bool sub_0000000141043810();   // 0x0000000141043810
bool sub_00000001410480A0();   // 0x00000001410480A0

inline unsigned int ReverseBits(unsigned int n)
{
    n = ((n >> 1) & 0x55) | ((n & 0x55) << 1);
    n = ((n >> 2) & 0x33) | ((n & 0x33) << 2);
    n = ((n >> 4) & 0x0F) | ((n & 0x0F) << 4);
    return n;
}

inline bool RegisterTrackedClass()
{
    RegisteredClass* pInfo = RegisterClass("CAnimationClip", (const void*)sub_00000001410497C0, (const void*)sub_0000000141049800, 0x68);
    g_0000000141E0F1C8 = (long long)pInfo;
    if (pInfo)
    {
        BeginTracking(pInfo);
        {
            Tracked tObject;
            g_0000000141E0F1D8 = (long long)sub_00000001407EEFF0();
            sub_00000001407EEE50(&tObject);
        }
    }
    return g_0000000141E0F1D8 != 0;
}

// Builds the two tables of reversed bytes, then registers the curve classes. False when there is no memory.
// Neither parameter is read; the name kept in the third home slot shows that there are two.
// 0x0000000141040B60
bool sub_0000000141040B60(void* pUnusedFirst, void* pUnusedSecond)
{
    g_0000000141E0F0B8 = (unsigned int*)AllocateObject(0x40C, 0x10);
    if (!g_0000000141E0F0B8)
        return false;
    unsigned int* pTable = g_0000000141E0F0B8;
    for (unsigned int i = 0; i < 256; ++i)
    {
        unsigned int n = ReverseBits(i);
        g_0000000141E0F0C0[i] = n;
        pTable[i] = n << 15;
    }
    pTable[256] = pTable[0];
    pTable[257] = pTable[1];
    pTable[258] = pTable[2];
    sub_0000000141043810();
    sub_00000001410480A0();
    RegisterTrackedClass();
    return true;
}
