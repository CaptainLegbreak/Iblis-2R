// iblis: std:c++17
typedef void* (*Alloc_141DE7268)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141DE7268 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlignment, nFlags) : sub_00000001407E2F70(nSize, nAlignment, nFlags);
}
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

struct MemberInfo;

// Describes one reflected class: its name, category, size and list of members.
struct ClassInfo
{
    const char* szName;                 // 0x00
    const char* szCategory;             // 0x08
    long long n10;                      // 0x10
    int nSize;                          // 0x18
    int n1C;                            // 0x1C
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38

    void AddMember(MemberInfo* pMember);   // 0x00000001407ECDB0
};

extern const char g_00000001417320E0[];   // 0x00000001417320E0

// One reflected member.
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    int nKind;                          // 0x08
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    int nIndex;                         // 0x28  -1 for none
    const char* szName;                 // 0x30
    const char* szCategory;             // 0x38

    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
    {
        pVtbl = g_00000001417320E0;
        nKind = nKindIn;
        szName = szNameIn;
        pValue = pValueIn;
        pTraits = pTraitsIn;
        pClass = pClassIn;
        nIndex = -1;
        szCategory = pClassIn ? pClassIn->szCategory : 0;
    }

    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct Callback
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Callback() : pObject(0), pfnCall(0) {}
};

// How many elements a list holds and how many fit.
struct ListSizes
{
    unsigned int nCount;                // 0x00
    unsigned int nCapacity;             // 0x04
    ListSizes() : nCount(0), nCapacity(0) {}
};

struct Storage
{
    void* pData;                        // 0x00
    ListSizes tSizes;                   // 0x08
    __forceinline Storage() : pData(0) {}
};

// A member's settings when its value is a plain number.
struct Traits78
{
    int n00;                            // 0x00
    Callback tCallback08;               // 0x08
    Callback tCallback18;               // 0x18
    Callback tCallback28;               // 0x28
    Callback tCallback38;               // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    void* p58;                          // 0x58
    Storage* pStorage;                  // 0x60
    char aUnk68[0x10];                  // 0x68
    Storage tStorage;                   // 0x78

    __forceinline Traits78() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};

extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(7, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755EA8;
    }
};

struct Member1 : Member1Base
{
    Traits78 tTraits;                    // 0x40

    __forceinline Member1(ClassInfo* pClass, const char* szName, void* pValue)
        : Member1Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

// Adds the member "Interpolator" after one of the same class. The compiler put the name in, so the second argument isn't read.
// 0x0000000140FAFB40
MemberInfo* sub_0000000140FAFB40(MemberInfo* pThis, const char* szName, void* pValue)
{
    return pThis->Add<Member1>("Interpolator", pValue);
}
