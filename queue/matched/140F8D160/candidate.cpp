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
    explicit Guid(int nValueIn) : nValue(nValueIn) {}
};

// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    int nKind;                          // 0x08
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    Guid tIndex;                        // 0x28
    const char* szName;                 // 0x30
    const char* szCategory;             // 0x38

    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_00000001417320E0), nKind(nKindIn), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
    }

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);
        return this;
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

struct StringMember : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA4E0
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

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
struct Object;
bool sub_0000000140F8E250(Object*);   // 0x0000000140F8E250
struct D2Object140F8E230Strc;
bool sub_0000000140F8E230(D2Object140F8E230Strc*);   // 0x0000000140F8E230
struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Handler() {}
    Handler(const Handler& tOther) { pfnCall = tOther.pfnCall; pObject = tOther.pObject; }
    void Set(void* p, void* pfn) { pfnCall = pfn; pObject = pfn ? p : 0; }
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

    explicit Settings(const char* szCaptionIn) : nFlags(0)
    {
        const __m128i tNone08 = {};
        _mm_storeu_si128((__m128i*)&tHandler08, tNone08);
        p48 = 0;
        const __m128i tNone18 = {};
        _mm_storeu_si128((__m128i*)&tHandler18, tNone18);
        n50 = 0;
        const __m128i tNone28 = {};
        _mm_storeu_si128((__m128i*)&tHandler28, tNone28);
        const __m128i tNone38 = {};
        _mm_storeu_si128((__m128i*)&tHandler38, tNone38);
        p60 = 0;
        szCaption = szCaptionIn;
    }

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

    // The settings of a handler, copied and then joined with others.
    Settings(const Settings& tOther, void* pfnCall, void* pObject) : nFlags(0)
    {
        tHandler08.Set(pObject, pfnCall);
        tHandler18.Set(0, 0);
        tHandler28.Set(0, 0);
        tHandler38.Set(0, 0);
        p48 = 0;
        n50 = 0;
        const __m128i tNone58 = {};
        _mm_storeu_si128((__m128i*)&szCaption, tNone58);
        sub_00000001407EED70((Settings_1407EED70*)this, (const Settings_1407EED70*)&tOther);
    }

    // A kind, joined with others.
    Settings(int n, const Settings& tOther) : nFlags(8)
    {
        tHandler08.Set(0, 0);
        tHandler18.Set(0, 0);
        tHandler28.Set(0, 0);
        tHandler38.Set(0, 0);
        p48 = 0;
        n50 = n;
        const __m128i tNone58 = {};
        _mm_storeu_si128((__m128i*)&szCaption, tNone58);
        sub_00000001407EED70((Settings_1407EED70*)this, (const Settings_1407EED70*)&tOther);
    }

    Settings(const Settings& tOther)
        : nFlags(tOther.nFlags), tHandler08(tOther.tHandler08), tHandler18(tOther.tHandler18), tHandler28(tOther.tHandler28),
          tHandler38(tOther.tHandler38), p48(tOther.p48), n50(tOther.n50), szCaption(tOther.szCaption), p60(tOther.p60)
    {
    }


    // These settings joined with others, as a new object.
    Settings With(const Settings& tOther) const
    {
        Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
};

// Registers the class with its reflected members.
// 0x0000000140F8D160
ClassInfo* sub_0000000140F8D160(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CProjectSettingsAssets";
    pClass->nSize = 0x180;
    MemberInfo* pLast = AddFirst<StringMember>(pClass, "IgnoredPaths", pObject + 0x58);
    Settings tBoth(0x18, Settings((void*)sub_0000000140F8E250));
    pLast = pLast->Apply(tBoth.With(Settings("Paths to ignore, matches substrings separated by <c>;</c>, begin with <c>/</c> (relative to pack Root Dir)")));
    pLast->pClass->szCategory = "Asset extensions";
    pLast = pLast->Add<Member_1407EA6A0>("EffectExtensions", pObject + 0x60);
    void* pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed effect file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("MeshExtensions", pObject + 0x70);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed mesh file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("ImageExtensions", pObject + 0x80);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed image file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("ImageAtlasExtensions", pObject + 0x90);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed image atlas file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("VectorFieldExtensions", pObject + 0xA0);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed vector-field file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("SoundExtensions", pObject + 0xB0);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed sound file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("SimCacheExtensions", pObject + 0xC0);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed sim-cache file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("FontExtensions", pObject + 0xD0);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed font file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast->pClass->szCategory = "Asset extensions (Rendering)";
    pLast = pLast->Add<Member_1407EA6A0>("FeatureSetExtensions", pObject + 0xE0);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed feature set file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("VertexShaderExtensions", pObject + 0xF0);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed vertex shader extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("FragmentShaderExtensions", pObject + 0x100);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed fragment shader extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("ShaderIncludeExtensions", pObject + 0x110);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed renderer interface file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast = pLast->Add<Member_1407EA6A0>("RendererInterfaceExtensions", pObject + 0x120);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed renderer interface file extensions"), (void*)sub_0000000140F8E230, pNone));
    pLast->pClass->szCategory = "Internal";
    pLast = pLast->Add<Member_1407EA6A0>("VideoExtensions", pObject + 0x130);
    pNone = sub_00000001403264A0(0);
    pLast = pLast->Apply(Settings(Settings("Allowed video file extensions"), (void*)sub_0000000140F8E230, pNone));
    pClass->Finish(pObject);
    return pClass;
}
