// iblis: std:c++17
#include <emmintrin.h>
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlignment, nFlags) : sub_00000001407E2F70(nSize, nAlignment, nFlags);
}

inline void* operator new(unsigned long long nSize, int) noexcept { return AllocateObject(nSize, 8); }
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

struct Settings_140F07AF0;
void sub_0000000140F07AF0(Settings_140F07AF0* pThis, Settings_140F07AF0* pOther);   // 0x0000000140F07AF0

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

    MemberInfo* sub_0000000140F7FF40(const char* szName, void* pValue);   // 0x0000000140F7FF40
    MemberInfo* sub_0000000140F5C460(const char* szName, void* pValue);   // 0x0000000140F5C460
    // Joins the settings of a whole number member with this one's.
    MemberInfo* sub_0000000140F072E0(const struct IntSettings& tOther);   // 0x0000000140F072E0
    // The same where the compiler put it in place.
    __forceinline MemberInfo* ApplyHere(const struct IntSettings& tOther);

    // Joins the settings of a number member with this one's.
    MemberInfo* Apply(const struct IntSettings& tSettings)
    {
        sub_0000000140F07AF0((struct Settings_140F07AF0*)((char*)this + 0x40), (struct Settings_140F07AF0*)&tSettings);
        return this;
    }

    // Joins the settings of a member of 4 numbers with this one's.
    MemberInfo* Apply(const struct Vec4Settings& tSettings);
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
void sub_00000001410448E0();   // 0x00000001410448E0
struct Owner_1410448B0
{
    static bool UpdateRange();   // 0x00000001410448B0
    // iblis: differs an ordinary member function there; only its address is taken here, as a plain pointer
};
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

    Settings() : nFlags(0)
    {
        tHandler08.pObject = 0;
        tHandler08.pfnCall = 0;
        tHandler18.pObject = 0;
        tHandler18.pfnCall = 0;
        tHandler28.pObject = 0;
        tHandler28.pfnCall = 0;
        tHandler38.pObject = 0;
        tHandler38.pfnCall = 0;
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = 0;
    }

    explicit Settings(struct EntryArray* pEntries) : nFlags(0)
    {
        tHandler08.pObject = 0;
        tHandler08.pfnCall = 0;
        tHandler18.pObject = 0;
        tHandler18.pfnCall = 0;
        tHandler28.pObject = 0;
        tHandler28.pfnCall = 0;
        tHandler38.pObject = 0;
        tHandler38.pfnCall = 0;
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = pEntries;
    }

    explicit Settings(const char* szCaptionIn) : nFlags(0)
    {
        tHandler08.pObject = 0;
        tHandler08.pfnCall = 0;
        tHandler18.pObject = 0;
        tHandler18.pfnCall = 0;
        tHandler28.pObject = 0;
        tHandler28.pfnCall = 0;
        tHandler38.pObject = 0;
        tHandler38.pfnCall = 0;
        p48 = 0;
        n50 = 0;
        p60 = 0;
        szCaption = szCaptionIn;
    }

    // Tells pfnCall of the changes; the object it is called on is none.
    explicit Settings(void* pfnCall) : nFlags(0)
    {
        tHandler08.pObject = 0;
        tHandler08.pfnCall = 0;
        tHandler18.pObject = 0;
        tHandler18.pfnCall = 0;
        tHandler28.pObject = 0;
        tHandler28.pfnCall = 0;
        tHandler38.pObject = 0;
        tHandler38.pfnCall = 0;
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = 0;
        tHandler08.Set(sub_00000001403264A0(0), pfnCall);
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

// Values paired with the names an editor shows for them.
// A name for one value of a member.
struct Entry
{
    const char* szName;                 // 0x00
    int nValue;                         // 0x08

    Entry(const char* szNameIn, int nValueIn) : szName(szNameIn), nValue(nValueIn) {}
};
struct Array_140816520;
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520
struct EntryArray
{
    Entry* pData;                       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    EntryArray() : pData(0), nSize(0), nCapacity(0) {}
    void PushBack(const Entry& tEntry)
    {
        unsigned int nOld = nSize;
        if (nOld >= nCapacity)
        {
            unsigned int nNeeded = nOld + 1;
            unsigned int nNew;
            if (!nNeeded)
                nNew = nNeeded + 8;
            else
            {
                nNew = nNeeded + 8 + (nNeeded >> 1);
                if (nNew < nNeeded)
                    return;
            }
            if (!sub_0000000140816520((Array_140816520*)this, nNew))
                return;
        }
        nSize = nOld + 1;
        new (&pData[nOld]) Entry(tEntry);
    }
    __forceinline ~EntryArray()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = 0;
        }
    }
};

// The settings of a number member: its smallest and largest value and the step an editor changes it by.
struct IntSettings : Settings
{
    int aLimits[3];                   // 0x68
    EntryArray tEntries;                // 0x78

    IntSettings(int nWhich, int tValue) : Settings(&tEntries)
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
    IntSettings(const char* szName, int nValue) : Settings(&tEntries) { tEntries.PushBack(Entry(szName, nValue)); }
    IntSettings(const IntSettings& tOther);   // 0x0000000140F075D0

    // These settings joined with others, as a new object.
    IntSettings With(const Settings& tOther) const
    {
        IntSettings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
    IntSettings With(const IntSettings& tOther) const
    {
        IntSettings tResult(*this);
        sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tOther);
        return tResult;
    }

    // Adds a name for one value.
    void PushName(const Entry& tEntry)
    {
        unsigned int nOld = tEntries.nSize;
        int nRoom = 1;
        if (nOld >= tEntries.nCapacity)
            nRoom = Reserve(nOld + 1);
        if (nRoom)
        {
            tEntries.nSize = nOld + 1;
            new (&tEntries.pData[nOld]) Entry(tEntry);
        }
    }
    int Reserve(unsigned int nNeeded)
    {
        unsigned int nNew;
        if (!nNeeded)
            nNew = nNeeded + 8;
        else
        {
            nNew = nNeeded + 8 + (nNeeded >> 1);
            if (nNew < nNeeded)
                return 0;
        }
        return sub_0000000140816520((Array_140816520*)&tEntries, nNew);
    }
};

__forceinline MemberInfo* MemberInfo::ApplyHere(const IntSettings& tOther)
{
    IntSettings* pOwn = (IntSettings*)((char*)this + 0x40);
    unsigned int nCount = tOther.tEntries.nSize;
    if (nCount)
    {
        unsigned int nTotal = pOwn->tEntries.nSize + nCount;
        if (nTotal > pOwn->tEntries.nCapacity)
            sub_0000000140816520((Array_140816520*)&pOwn->tEntries, nTotal);
        for (unsigned int i = 0; i < nCount; ++i)
        {
            Entry tEntry(tOther.tEntries.pData[i].szName, tOther.tEntries.pData[i].nValue);
            pOwn->PushName(tEntry);
        }
    }
    if (tOther.nFlags & 4)
        pOwn->aLimits[2] = tOther.aLimits[2];
    if (tOther.nFlags & 1)
        pOwn->aLimits[0] = tOther.aLimits[0];
    if (tOther.nFlags & 2)
        pOwn->aLimits[1] = tOther.aLimits[1];
    sub_00000001407EED70((Settings_1407EED70*)pOwn, (const Settings_1407EED70*)&tOther);
    return this;
}


// 4 numbers of one value.
struct Vec4
{
    float a[4];

    Vec4() {}
    explicit Vec4(float x) { a[0] = x; a[1] = x; a[2] = x; a[3] = x; }
};
struct Settings_140F803B0;
void sub_0000000140F803B0(Settings_140F803B0* pThis, Settings_140F803B0* pOther);   // 0x0000000140F803B0
struct Entries4
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    __forceinline ~Entries4()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = 0;
        }
    }
};

// The settings of a member of 4 numbers.
struct alignas(16) Vec4Settings : Settings
{
    Vec4 aLimits[3];                   // 0x68
    Entries4 tEntries;

    Vec4Settings();   // 0x0000000140F5D2B0
    Vec4Settings(int nWhich, const Vec4& tValue) : Vec4Settings()
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
};

inline MemberInfo* MemberInfo::Apply(const Vec4Settings& tSettings)
{
    sub_0000000140F803B0((struct Settings_140F803B0*)((char*)this + 0x40), (struct Settings_140F803B0*)&tSettings);
    return this;
}

float sub_0000000140EDB560();   // 0x0000000140EDB560
inline float PlusInfinity()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
}

// Registers the class with its reflected members.
// 0x0000000141043AB0
ClassInfo* sub_0000000141043AB0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CSamplerCurve";
    pClass->nSize = 0xD8;
    AddFirst<StringMember>(pClass, "BindingSemantic", pObject + 0xD0)
        ->Apply(Settings("BindingSemantic"))
        ->Add<IntMember>("ValueType", pObject + 0x64)
        ->sub_0000000140F072E0(IntSettings(2, 1).With(IntSettings("Float1", 1)).With(IntSettings("Float2", 2)).With(IntSettings("Float3", 3)).With(IntSettings("Float4", 4)).With(Settings((void*)sub_00000001410448E0)))
        ->Add<IntMember>("Interpolator", pObject + 0x60)
        ->sub_0000000140F072E0(IntSettings(2, 1).With(IntSettings("Step", 0)).With(IntSettings("Linear", 1)).With(IntSettings("Spline", 2)))
        ->sub_0000000140F7FF40("Times", pObject + 0x68)
        ->Apply(Settings((void*)Owner_1410448B0::UpdateRange))
        ->sub_0000000140F7FF40("FloatValues", pObject + 0x78)
        ->sub_0000000140F7FF40("FloatTangents", pObject + 0x88)
        ->sub_0000000140F5C460("MinLimits", pObject + 0x98)
        ->Apply(Vec4Settings(2, Vec4(sub_0000000140EDB560())))
        ->sub_0000000140F5C460("MaxLimits", pObject + 0xA8)
        ->Apply(Vec4Settings(2, Vec4(PlusInfinity())));
    pClass->Finish(pObject);
    return pClass;
}
