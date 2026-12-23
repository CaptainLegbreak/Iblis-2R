#include <emmintrin.h>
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

// A member's place in the class's list, -1 for none.
struct Place
{
    int nValue;
    Place() : nValue(-1) {}
};

// An array of pointers to members.
struct MemberList
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    MemberList() : pData(0), nSize(0), nCapacity(0) {}
};

// Describes one reflected class: its name, category, size and list of members.
struct ClassInfo
{
    const char* szName;                 // 0x00
    const char* szCategory;             // 0x08
    Place tTitle;                       // 0x10  the member shown as the title
    Place tDescription;                 // 0x14  the member shown as the description
    int nSize;                          // 0x18
    int n1C;                            // 0x1C
    MemberList tMembers;                // 0x20
    MemberList tOther;                  // 0x30

    ClassInfo() : szCategory("General"), n1C(0) {}

    void AddMember(MemberInfo* pMember);   // 0x00000001407ECDB0
    void Finish(void* pObject);   // 0x00000001407ECE20
};

inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}

extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Pair_1407EED70
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

struct Settings_1407EED70
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_1407EED70 tPair08;     // 0x08
    Pair_1407EED70 tPair18;     // 0x18
    Pair_1407EED70 tPair28;     // 0x28
    Pair_1407EED70 tPair38;     // 0x38
    char pad48[0x8];
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
};

// Copies every field the source sets over this one and merges its flags.
// 0x00000001407EED70
static __declspec(noinline) void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther)
{
    if (pOther->p58)
        pThis->p58 = pOther->p58;
    if (pOther->nFlags & 8)
        pThis->n50 = pOther->n50;
    if (pOther->tPair08.p0 || pOther->tPair08.p8)
    {
        pThis->tPair08.p8 = pOther->tPair08.p8;
        pThis->tPair08.p0 = pOther->tPair08.p0;
    }
    if (pOther->tPair18.p0 || pOther->tPair18.p8)
    {
        pThis->tPair18.p8 = pOther->tPair18.p8;
        pThis->tPair18.p0 = pOther->tPair18.p0;
    }
    if (pOther->tPair28.p0 || pOther->tPair28.p8)
    {
        pThis->tPair28.p8 = pOther->tPair28.p8;
        pThis->tPair28.p0 = pOther->tPair28.p0;
    }
    if (pOther->tPair38.p0 || pOther->tPair38.p8)
    {
        pThis->tPair38.p8 = pOther->tPair38.p8;
        pThis->tPair38.p0 = pOther->tPair38.p0;
    }
    pThis->nFlags |= pOther->nFlags;
}

// An index that starts out as none.
struct Guid
{
    int nValue;                         // 0x00
    Guid() {}
};

// A name as a member keeps it.
struct Name
{
    const char* sz;
    Name() {}
    Name(const char* s) : sz(s) {}
    Name& operator=(const Name& t) { sz = t.sz; return *this; }
};
struct Kind { unsigned int nValue; Kind() {} Kind(int n) : nValue(n) {} Kind(int nKind, bool bList) { nValue = nKind; if (bList) nValue |= 0x80000000; } void Set(int nKind, bool bList) { nValue = nKind; if (bList) nValue |= 0x80000000; } };
// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    Kind tKind;                         // 0x08
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    Guid tIndex;                        // 0x28
    Name szName;                 // 0x30
    const char* szCategory;             // 0x38

    __forceinline MemberInfo(int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
    {
        pVtbl = g_00000001417320E0;
        tKind.nValue = nKindIn;
        if (bList)
            tKind.nValue |= 0x80000000;
        pValue = pValueIn;
        pTraits = pTraitsIn;
        pClass = pClassIn;
        tIndex.nValue = -1;
        szName = szNameIn;
        szCategory = pClassIn ? pClassIn->szCategory : 0;
    }

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);
        return this;
    }

    MemberInfo* sub_00000001407E9C00(const char* szName, void* pValue);   // 0x00000001407E9C00
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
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

struct Member_1407EA6A0 : MemberInfo
{
    char aUnk40[0x98];                  // 0x40

    Member_1407EA6A0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA6A0
};

// Adds a class's first member.
template <class T>
__forceinline MemberInfo* AddFirst(ClassInfo* pClass, const char* szName, void* pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
    pClass->AddMember(pMember);
    return pMember;
}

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

struct Slot
{
    long long nValue;                   // 0x00
    Slot();   // 0x00000001407E3970
};

// A member's settings when it holds a list.
struct Traits88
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
    Slot aSlots[2];                     // 0x68
    Storage tList;                      // 0x78
    Storage tStorage;                   // 0x88

    __forceinline Traits88() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};

extern const char g_0000000141755E28[];   // 0x0000000141755E28
extern long long g_0000000141DE8040;   // 0x0000000141DE8040
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28;
    }
};

struct Member1 : Member1Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member1(ClassInfo* pClass, const char* szName, void* pValue)
        : Member1Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141DE8040;
    }
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
bool sub_00000001407E9260();   // 0x00000001407E9260
struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    void Set(void* p, void* pfn) { pfnCall = pfn; pObject = pfn ? p : 0; }
};

// What a member's editor shows and does: flags, four handlers, a kind and a caption.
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

    // Tells pfnCall of the changes; the object it is called on is none.
    explicit Settings(void* pfnCall) : nFlags(0), p48(0), n50(0)
    {
        const __m128i tNone18 = {};
        _mm_storeu_si128((__m128i*)&tHandler18, tNone18);
        const __m128i tNone28 = {};
        _mm_storeu_si128((__m128i*)&tHandler28, tNone28);
        const __m128i tNone38 = {};
        _mm_storeu_si128((__m128i*)&tHandler38, tNone38);
        _mm_storeu_si128((__m128i*)&szCaption, tNone38);
        tHandler08.Set(sub_00000001403264A0(0), pfnCall);
    }
};

// Registers the class with its reflected members.
// 0x00000001407E8C50
ClassInfo* sub_00000001407E8C50(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CCompilerBlobCache";
    pClass->nSize = 0xC0;
    MemberInfo* pLast = AddFirst<StringMember>(pClass, "ClassName", pObject + 0x50);
    pLast = pLast->Apply(Settings((void*)sub_00000001407E9260));
    pLast = pLast->Add<IntMember>("Identifier", pObject + 0x58);
    pLast = pLast->Apply(Settings((void*)sub_00000001407E9260));
    pLast = pLast->sub_00000001407E9C00("Blob", pObject + 0x60);
    pLast = pLast->Apply(Settings((void*)sub_00000001407E9260));
    pLast = pLast->Add<Member1>("GPUBindingPoints", pObject + 0x70);
    pLast = pLast->Apply(Settings((void*)sub_00000001407E9260));
    pLast = pLast->sub_00000001407E9C00("RuntimeExternalsBlob", pObject + 0x80);
    pLast = pLast->Apply(Settings((void*)sub_00000001407E9260));
    pLast = pLast->Add<Member_1407EA6A0>("RuntimeExternalNames", pObject + 0x90);
    pLast = pLast->Apply(Settings((void*)sub_00000001407E9260));
    pLast = pLast->Add<Member_1407EA6A0>("RuntimeExternalMangledCalls", pObject + 0xA0);
    pLast = pLast->Apply(Settings((void*)sub_00000001407E9260));
    pClass->Finish(pObject);
    return pClass;
}
