#include <emmintrin.h>
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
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

    ClassInfo() : szCategory("General"), n10(-1), n1C(0), p20(0), p28(0), p30(0), p38(0) {}

    void AddMember(MemberInfo* pMember);   // 0x00000001407ECDB0
    void Finish(void* pObject);   // 0x00000001407ECE20
};

inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}

extern const char g_00000001417320E0[];   // 0x00000001417320E0

// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    unsigned int nKind;                 // 0x08, the top bit marks a list
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    int nIndex;                         // 0x28
    const char* szName;                 // 0x30
    const char* szCategory;             // 0x38

    MemberInfo(int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
    {
        pVtbl = g_00000001417320E0;
        pValue = pValueIn;
        SetKind(nKindIn, bList);
        szName = szNameIn;
        pTraits = pTraitsIn;
        pClass = pClassIn;
        nIndex = -1;
        szCategory = pClassIn ? pClassIn->szCategory : 0;
    }

    void SetKind(int nKindIn, bool bList)
    {
        if (bList)
            nKind = nKindIn | 0x80000000;
        else
            nKind = nKindIn;
    }

    MemberInfo* sub_0000000140F76A50(const char* szName, void* pValue);   // 0x0000000140F76A50
    MemberInfo* sub_00000001407E9D10(const char* szName, void* pValue);   // 0x00000001407E9D10
    template <class T>
    MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct StringMember : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA4E0
};

struct IntMember : MemberInfo
{
    char aUnk40[0x88];                  // 0x40

    IntMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA550
};

// Adds a class's first member.
template <class T>
inline MemberInfo* AddFirst(ClassInfo* pClass, const char* szName, void* pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
    pClass->AddMember(pMember);
    return pMember;
}

// A list: its elements, how many it holds and how many fit.
struct Storage
{
    void* pData;                        // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nCapacity;             // 0x0C
    Storage() : pData(0), nCount(0), nCapacity(0) {}
};

// A member's settings when its value is a plain number.
struct Traits78
{
    int n00;                            // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    int n50;                            // 0x50
    void* p58;                          // 0x58
    Storage* pStorage;                  // 0x60
    char aUnk68[0x10];                  // 0x68
    Storage tStorage;                   // 0x78

    Traits78() : n00(0), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0), p40(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};

extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct TypeMemberBase : MemberInfo
{
    TypeMemberBase(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(7, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755EA8;
    }
};

struct TypeMember : TypeMemberBase
{
    Traits78 tTraits;                    // 0x40

    TypeMember(ClassInfo* pClass, const char* szName, void* pValue)
        : TypeMemberBase(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

struct Settings_1407EED70;
void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
};

// What a member's editor shows and does: flags, four handlers, a kind and a caption. Not original: the empty handlers are
// cleared with SSE stores, from the zeros the original used.
struct Settings
{
    unsigned int nFlags;                // 0x00
    Handler tHandler08;                 // 0x08
    Handler tHandler18;                 // 0x18
    Handler tHandler28;                 // 0x28
    Handler tHandler38;                 // 0x38
    void* p48;                          // 0x48
    int n50;                            // 0x50
    const char* szCaption;              // 0x58
    void* p60;                          // 0x60

    Settings() : nFlags(0), p48(0), n50(0)
    {
        const __m128i tNone08 = {};
        _mm_storeu_si128((__m128i*)&tHandler08, tNone08);
        const __m128i tNone18 = {};
        _mm_storeu_si128((__m128i*)&tHandler18, tNone18);
        const __m128i tNone28 = {};
        _mm_storeu_si128((__m128i*)&tHandler28, tNone28);
        const __m128i tNone38 = {};
        _mm_storeu_si128((__m128i*)&tHandler38, tNone38);
        const __m128i tNone58 = {};
        _mm_storeu_si128((__m128i*)&szCaption, tNone58);
    }

    static Settings Kind(int n)
    {
        Settings tResult;
        tResult.n50 = n;
        tResult.nFlags = 8;
        return tResult;
    }

    void ApplyTo(MemberInfo* pMember) const { sub_00000001407EED70((Settings_1407EED70*)((char*)pMember + 0x40), (const Settings_1407EED70*)this); }
};

// Registers the class with its reflected members.
// 0x0000000140F73470
ClassInfo* sub_0000000140F73470(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CLayerCompileCacheRendererProperty";
    pClass->nSize = 0x80;
    pClass->szCategory = "Internal";
    MemberInfo* pLast = AddFirst<StringMember>(pClass, "PropertyName", pObject + 0x50);
    pLast = pLast->Add<TypeMember>("PropertyType", pObject + 0x58);
    pLast = pLast->sub_0000000140F76A50("PropertyValueNumeric", pObject + 0x5C);
    pLast = pLast->Add<StringMember>("PropertyValueStr", pObject + 0x70);
    Settings tSettings = Settings::Kind(0xD);
    tSettings.ApplyTo(pLast);
    pLast = pLast->sub_00000001407E9D10("PropertySemantic", pObject + 0x78);
    pClass->Finish(pObject);
    return pClass;
}
