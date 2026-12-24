// iblis: std:c++17
#include <emmintrin.h>
typedef void* (*Alloc_141CF8060)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141CF8060 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

typedef void (*Free_141CF8068)(void* pMemory, int nFlags);
extern Free_141CF8068 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlignment, nFlags) : sub_0000000140771E50(nSize, nAlignment, nFlags);
}

inline void* operator new(unsigned long long nSize, int) noexcept { return AllocateObject(nSize, 8); }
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

    void AddMember(MemberInfo* pMember);   // 0x000000014077BC90
    void Finish(void* pObject);   // 0x000000014077BD00
};

inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}

extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Pair_14077DC50
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};

struct Settings_14077DC50
{
    unsigned int nFlags;        // 0x00
    char pad04[0x4];
    Pair_14077DC50 tPair08;     // 0x08
    Pair_14077DC50 tPair18;     // 0x18
    Pair_14077DC50 tPair28;     // 0x28
    Pair_14077DC50 tPair38;     // 0x38
    char pad48[0x8];
    int n50;                    // 0x50
    char pad54[0x4];
    void* p58;                  // 0x58
};

// Copies every field the source sets over this one and merges its flags.
// 0x000000014077DC50
static __declspec(noinline) void sub_000000014077DC50(Settings_14077DC50* pThis, const Settings_14077DC50* pOther)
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

struct Settings_140E837C0;
void sub_0000000140E837C0(Settings_140E837C0* pThis, Settings_140E837C0* pOther);   // 0x0000000140E837C0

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
        : pVtbl(g_0000000141645A60), nKind(nKindIn), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
    }

    // The same for a member that follows another.
    __forceinline MemberInfo(int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
    {
        pVtbl = g_0000000141645A60;
        pValue = pValueIn;
        SetKind(nKindIn, bList);
        szName = szNameIn;
        pTraits = pTraitsIn;
        pClass = pClassIn;
        tIndex.nValue = -1;
        szCategory = pClassIn ? pClassIn->szCategory : 0;
    }

    void SetKind(int nKindIn, bool bList)
    {
        if (bList)
            nKind = nKindIn | 0x80000000;
        else
            nKind = nKindIn;
    }

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_000000014077DC50((Settings_14077DC50*)((char*)this + 0x40), (const Settings_14077DC50*)&tSettings);
        return this;
    }

    MemberInfo* sub_0000000140778BF0(const char* szName, void* pValue);   // 0x0000000140778BF0
    MemberInfo* sub_0000000140E82E60(const char* szName, void* pValue);   // 0x0000000140E82E60
    // Joins the settings of a number member with this one's.
    MemberInfo* Apply(const struct NumberSettings& tSettings)
    {
        sub_0000000140E837C0((struct Settings_140E837C0*)((char*)this + 0x40), (struct Settings_140E837C0*)&tSettings);
        return this;
    }

    MemberInfo* Apply(const struct IntSettings& tSettings)
    {
        sub_0000000140E837C0((struct Settings_140E837C0*)((char*)this + 0x40), (struct Settings_140E837C0*)&tSettings);
        return this;
    }

    // The same as Apply, out of line.
    MemberInfo* sub_0000000140E82F10(const struct IntSettings& tSettings);   // 0x0000000140E82F10
    MemberInfo* sub_0000000140E82F10(const struct NumberSettings& tSettings);   // 0x0000000140E82F10
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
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

extern const char g_0000000141668D78[];   // 0x0000000141668D78
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x7, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141668D78;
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

extern const char g_0000000141668D78_Second[];   // 0x0000000141668D78
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member2Base : MemberInfo
{
    __forceinline Member2Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x7, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141668D78_Second;
    }
};

struct Member2 : Member2Base
{
    Traits78 tTraits;                    // 0x40

    __forceinline Member2(ClassInfo* pClass, const char* szName, void* pValue)
        : Member2Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
int sub_0000000140F074E0(char*);   // 0x0000000140F074E0
struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Handler() {}
    Handler(const Handler& tOther) { pfnCall = tOther.pfnCall; pObject = tOther.pObject; }
    void Set(void* p, void* pfn) { pfnCall = pfn; pObject = pfn ? p : 0; }
};

// A flag that some members carry; what it does is not known.
enum Mark { HIDDEN = 16 };

// Says that a part of the settings is built out of line.
enum Push { PUSH };
enum PushB { PUSHB };
enum Late { LATE };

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

    explicit Settings(struct EntryArray** ppEntries);   // 0x000000014077DB70
    Settings(Late, struct EntryArray* pEntries) : nFlags(0) { p60 = pEntries; }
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
    explicit Settings(int nKind) : nFlags(0)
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
        n50 = nKind;
        szCaption = 0;
        p60 = 0;
        nFlags = 8;
    }
    explicit Settings(Mark) : nFlags(0)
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
        nFlags = HIDDEN;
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
        tHandler08.Set(sub_00000001402DCFB0(0), pfnCall);
    }
    explicit Settings(struct Handler38* pfnCall) : nFlags(0)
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
        tHandler38.Set(sub_00000001402DCFB0(0), (void*)pfnCall);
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
        sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tOther);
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
struct Array_1407A5400;
bool sub_00000001407A5400(Array_1407A5400* pArray, unsigned int nCount);   // 0x00000001407A5400
struct Index_140EE59B0
{
    int nValue;
    Index_140EE59B0(const Index_140EE59B0& tOther);
};
struct EntryArray
{
    Entry* pData;                       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    EntryArray() : pData(0), nSize(0), nCapacity(0) {}
    // How much room to make for n elements.
    static unsigned int Grown(unsigned int n)
    {
        if (n == 0)
            return n + 8;
        return n + 8 + (n >> 1);
    }
    // The same as PushBack, out of line.
    Index_140EE59B0 Add(const Entry& tEntry);   // 0x0000000140EE59B0
    int PushBack(const Entry& tEntry)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNeeded = nIndex + 1;
            unsigned int nNew = Grown(nNeeded);
            if (nNew < nNeeded)
                return -1;
            if (!sub_00000001407A5400((Array_1407A5400*)this, nNew))
                return -1;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Entry(tEntry);
        return nIndex;
    }
};

// The settings of a number member: its smallest and largest value and the step an editor changes it by.
struct NumberSettings : Settings
{
    float aLimits[3];                   // 0x68
    EntryArray tEntries;                // 0x78

    NumberSettings(int nWhich, float tValue) : Settings(&tEntries)
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
    NumberSettings(const char* szName, const int& nValue) : Settings(&tEntries) { tEntries.PushBack(Entry(szName, nValue)); }
    NumberSettings(const NumberSettings& tOther);   // 0x0000000140E832A0
    ~NumberSettings();   // 0x0000000140779190
    // The same as the first constructor, with the fields cleared in the order of the out-of-line functions.
    NumberSettings(Late, int nWhich, const float& tValue) : Settings(LATE, &tEntries)
    {
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        aLimits[nWhich] = tValue;
        tHandler08.pObject = 0;
        tHandler08.pfnCall = 0;
        tHandler18.pObject = 0;
        tHandler18.pfnCall = 0;
        tHandler28.pObject = 0;
        tHandler28.pfnCall = 0;
        tHandler38.pObject = 0;
        tHandler38.pfnCall = 0;
        nFlags = 1 << nWhich;
    }

    // These settings joined with others, as a new object.
    NumberSettings With(const Settings& tOther) const
    {
        NumberSettings tResult(*this);
        sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tOther);
        return tResult;
    }
    NumberSettings With(const NumberSettings& tOther) const
    {
        NumberSettings tResult(*this);
        sub_0000000140E837C0((Settings_140E837C0*)&tResult, (Settings_140E837C0*)&tOther);
        return tResult;
    }
};

// The same for a whole number.
struct IntSettings : Settings
{
    int aLimits[3];                   // 0x68
    EntryArray tEntries;                // 0x78

    IntSettings(int nWhich, int nValue) : Settings(&tEntries)
    {
        aLimits[nWhich] = nValue;
        nFlags = 1 << nWhich;
    }
    __forceinline IntSettings(const char* szName, const int& nValue) : Settings(&tEntries) { tEntries.PushBack(Entry(szName, nValue)); }
    IntSettings(const IntSettings& tOther);   // 0x0000000140E832A0
    ~IntSettings();   // 0x0000000140779190
    IntSettings(PushB, const char* szName, int nValue) : Settings((EntryArray**)&tEntries) { tEntries.Add(Entry(szName, nValue)); }

    // These settings joined with others, as a new object.
    IntSettings With(const Settings& tOther) const
    {
        IntSettings tResult(*this);
        sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tOther);
        return tResult;
    }
    IntSettings With(const IntSettings& tOther) const
    {
        IntSettings tResult(*this);
        sub_0000000140E837C0((Settings_140E837C0*)&tResult, (Settings_140E837C0*)&tOther);
        return tResult;
    }
};

// The settings that hold a caption, built out of line.
// 0x0000000140EE7900
static __declspec(noinline) Settings LateCaption(const char* szCaption)
{
    return Settings(szCaption);
}

// The settings that hold only the flag 16, built out of line.
// 0x0000000140EE7980
static __declspec(noinline) Settings LateHidden()
{
    return Settings(HIDDEN);
}

// The settings that hold a kind, built out of line.
// 0x0000000140EE7940
static __declspec(noinline) Settings LateKind(int nKind)
{
    return Settings(nKind);
}

// The settings of a number member that starts with a value, built out of line.
// 0x0000000140EE7B00
static __declspec(noinline) NumberSettings sub_0000000140EE7B00(const float& tValue)
{
    return NumberSettings(LATE, 2, tValue);
}

// The settings of a number member with a smallest value, built out of line.
// 0x0000000140EE7B50
static __declspec(noinline) NumberSettings sub_0000000140EE7B50(const float& tValue)
{
    return NumberSettings(LATE, 0, tValue);
}

// Infinity.
// 0x0000000140771F30
static __declspec(noinline) float sub_0000000140771F30()
{
    return _mm_cvtss_f32(_mm_castsi128_ps(_mm_cvtsi32_si128(0x7F800000)));
}

// The settings of a number member with one named value, built out of line.
// 0x0000000140EE54D0
static __declspec(noinline) IntSettings sub_0000000140EE54D0(const char* szName, const int& nValue)
{
    return IntSettings(szName, nValue);
}

// The settings joined with others of the same kind, as a new object.
// 0x0000000140E82F80
static __declspec(noinline) IntSettings operator>>(const IntSettings& tFirst, const IntSettings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_0000000140E837C0((Settings_140E837C0*)&tResult, (Settings_140E837C0*)&tSecond);
    return tResult;
}
// The same with settings that any member has.
// 0x0000000140E82EE0
static __declspec(noinline) IntSettings operator<<(const IntSettings& tFirst, const Settings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tSecond);
    return tResult;
}

// The settings joined with others of the same kind, as a new object.
// 0x0000000140E82F80
static __declspec(noinline) NumberSettings operator>>(const NumberSettings& tFirst, const NumberSettings& tSecond)
{
    NumberSettings tResult(tFirst);
    sub_0000000140E837C0((Settings_140E837C0*)&tResult, (Settings_140E837C0*)&tSecond);
    return tResult;
}
// The same with settings that any member has.
// 0x0000000140E82EE0
static __declspec(noinline) NumberSettings operator<<(const NumberSettings& tFirst, const Settings& tSecond)
{
    NumberSettings tResult(tFirst);
    sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tSecond);
    return tResult;
}

// Registers the class with its reflected members.
// 0x0000000140F04AD0
ClassInfo* sub_0000000140F04AD0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CProjectSettingsScene";
    pClass->nSize = 0x70;
    pClass->szCategory = "Axis system";
    AddFirst<Member1>(pClass, "CoordinateFrame", pObject + 0x54)
        ->Apply(IntSettings(2, 0).With(IntSettings("Right_Handed_Y_Up", 0)).With(IntSettings("Right_Handed_Z_Up", 1)).With(IntSettings("Left_Handed_Y_Up", 2)).With(IntSettings("Left_Handed_Z_Up", 3)).With(IntSettings("Custom", 4)).With(Settings(HIDDEN)).With(Settings("Global Coordinate frame")))
        ->sub_0000000140778BF0("CoordinateFrameAxisX", pObject + 0x58)
        ->Apply(IntSettings(2, 1).With(IntSettings("Left", 0)).With(IntSettings("Right", 1)).With(IntSettings("Down", 2)).With(IntSettings("Up", 3)).With(IntSettings("Backward", 4)).With(IntSettings("Forward", 5)).With(Settings(HIDDEN)).With(Settings((Handler38*)sub_0000000140F074E0)).With(Settings("Global Coordinate frame custom X axis")))
        ->sub_0000000140778BF0("CoordinateFrameAxisY", pObject + 0x5C)
        ->Apply(IntSettings(2, 3).With(IntSettings("Left", 0)).With(IntSettings("Right", 1)).With(IntSettings("Down", 2)).With(IntSettings("Up", 3)).With(IntSettings("Backward", 4)).With(IntSettings("Forward", 5)).With(Settings(HIDDEN)).With(Settings((Handler38*)sub_0000000140F074E0)).With(Settings("Global Coordinate frame custom Y axis")))
        ->sub_0000000140778BF0("CoordinateFrameAxisZ", pObject + 0x60)
        ->Apply(IntSettings(2, 4).With(IntSettings("Left", 0)).With(IntSettings("Right", 1)).With(IntSettings("Down", 2)).With(IntSettings("Up", 3)).With(IntSettings("Backward", 4)).With(IntSettings("Forward", 5)).With(Settings(HIDDEN)).With(Settings((Handler38*)sub_0000000140F074E0)).With(Settings("Global Coordinate frame custom Z axis")))
        ->Add<Member2>("DistanceUnits", pObject + 0x64)
        ->sub_0000000140E82F10(IntSettings(2, 0).With(IntSettings("Nanometer", 2)).With(IntSettings("Micrometer", 3)).With(IntSettings("Millimeter", 4)).With(IntSettings("Centimeter", 5)).With(IntSettings("Meter", 0)).With(IntSettings("Kilometer", 6)).With(IntSettings("Inch", 8)).With(IntSettings("Foot", 9)).With(IntSettings("Yard", 10)) >> IntSettings(PUSHB, "Mile", 13) >> sub_0000000140EE54D0("NauticalMile", 14) >> sub_0000000140EE54D0("AstronomicalUnit", 15) >> sub_0000000140EE54D0("Lightyear", 16) >> sub_0000000140EE54D0("Parsec", 17) << LateHidden() << LateCaption("Global Unit system"))
        ->sub_0000000140E82E60("MaxDistanceBeforeTeleport", pObject + 0x68)
        ->sub_0000000140E82F10(sub_0000000140EE7B50(0.0f) << LateKind(17) >> sub_0000000140EE7B00(sub_0000000140771F30()) << LateHidden() << LateCaption("Max distance in a frame before movement considered as teleporting."));
    pClass->Finish(pObject);
    return pClass;
}
