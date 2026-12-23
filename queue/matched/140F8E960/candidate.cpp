// iblis: std:c++17
typedef void* (*Alloc_141DE7268)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141DE7268 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

typedef void (*Free_141DE7278)(void* pMemory, int nFlags);
extern Free_141DE7278 g_0000000141DE7278;   // 0x0000000141DE7278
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

struct Settings_140F07D70;
void sub_0000000140F07D70(Settings_140F07D70* pThis, Settings_140F07D70* pOther);   // 0x0000000140F07D70

// Copies every field the source sets over this one and merges its flags.
void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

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

    MemberInfo* sub_0000000140F5C530(const char* szName, void* pValue);   // 0x0000000140F5C530
    MemberInfo* sub_0000000140F5C6D0(const char* szName, void* pValue);   // 0x0000000140F5C6D0
    MemberInfo* sub_0000000140F07190(const char* szName, void* pValue);   // 0x0000000140F07190
    MemberInfo* sub_0000000140F07110(const char* szName, void* pValue);   // 0x0000000140F07110
    // Joins the settings of an on/off member with this one's.
    MemberInfo* Apply(const struct SwitchSettings& tSettings)
    {
        sub_0000000140F07D70((struct Settings_140F07D70*)((char*)this + 0x40), (struct Settings_140F07D70*)&tSettings);
        return this;
    }

    // Joins the settings of a whole number member with this one's.
    MemberInfo* sub_0000000140F072E0(const struct IntSettings& tOther);   // 0x0000000140F072E0
    // The same where the compiler put it in place.
    __forceinline MemberInfo* ApplyHere(const struct IntSettings& tOther);

    // Joins the settings of a number member with this one's.
    MemberInfo* Apply(const struct NumberSettings& tSettings)
    {
        sub_0000000140F07AF0((struct Settings_140F07AF0*)((char*)this + 0x40), (struct Settings_140F07AF0*)&tSettings);
        return this;
    }

    MemberInfo* Apply(const struct IntSettings& tSettings)
    {
        sub_0000000140F07AF0((struct Settings_140F07AF0*)((char*)this + 0x40), (struct Settings_140F07AF0*)&tSettings);
        return this;
    }

    // Names the category that the class's next members are listed under.
    MemberInfo* Category(const char* szNameIn)
    {
        pClass->szCategory = szNameIn;
        return this;
    }

    // Joins the settings of a member of 4 numbers with this one's.
    MemberInfo* Apply(const struct Vec4Settings& tSettings);
    // The same as Apply, out of line.
    MemberInfo* sub_0000000140F07240(const struct IntSettings& tSettings);   // 0x0000000140F07240
    MemberInfo* sub_0000000140F07240(const struct NumberSettings& tSettings);   // 0x0000000140F07240
    // Joins the settings of a member of two numbers with this one's.
    MemberInfo* Apply(const struct Vec2Settings& tSettings);
    MemberInfo* sub_0000000140F07290(const struct SwitchSettings& tSettings);   // 0x0000000140F07290
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct Member_140F079B0 : MemberInfo
{
    char aUnk40[0x80];                  // 0x40

    Member_140F079B0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F079B0
};

struct Member_140F07A50 : MemberInfo
{
    char aUnk40[0x88];                  // 0x40

    Member_140F07A50(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F07A50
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
bool sub_00000001400A8580();   // 0x00000001400A8580
int sub_0000000140F91200(char*);   // 0x0000000140F91200
int sub_0000000140F91210(char*);   // 0x0000000140F91210
int sub_0000000140F91220(char*);   // 0x0000000140F91220
int sub_0000000140F91240(char*);   // 0x0000000140F91240
struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Handler() {}
    Handler(const Handler& tOther) { pfnCall = tOther.pfnCall; pObject = tOther.pObject; }
    void Set(const struct Method& tMethod, const struct Method& tAgain);
    void Set(void* p, void* pfn) { pfnCall = pfn; pObject = pfn ? p : 0; }
};

// Not original: gives a value its own stack place, as in the original, by keeping its address in a local for a moment.
// No code comes from it, and the form the original used is unknown. Used in 3 places here: the smallest value of a number, of
// two numbers and of four (the first value of two numbers goes through the same line).
#define KEEP_PLACE(tValue)      \
    const void* apPlace[1];     \
    apPlace[0] = &tValue

enum Late { LATE };

// A member function that is called when a value changes: its address and what is added to the object it is called on.
struct RawMethod
{
    void* pfnCall;                      // 0x00
    int nAdjust;                        // 0x08
    int nUnk0C;
    RawMethod(void* pfnCallIn) : pfnCall(pfnCallIn), nAdjust(0) {}
};

struct Method : RawMethod
{
    Method(const RawMethod& tOther) : RawMethod(tOther) {}
};

enum Handler08Tag { HANDLER08 };

inline void Handler::Set(const Method& tMethod, const Method& tAgainIn)
{
    void* pResult = sub_00000001403264A0((void*)(long long)tMethod.nAdjust);
    Method tAgain = tAgainIn;
    pObject = pResult;
    pfnCall = tAgain.pfnCall;
}

enum Handler38Tag { HANDLER38 };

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

    Settings(Handler38Tag, const Method& tMethodIn, const Method& tAgain) : nFlags(0)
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
        tHandler38.Set(tMethodIn, tAgain);
    }

    Settings(Handler08Tag, const Method& tMethodIn, const Method& tAgain) : nFlags(0)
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
        tHandler08.Set(tMethodIn, tAgain);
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
        tHandler38.Set(sub_00000001403264A0(0), (void*)pfnCall);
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
struct Entry
{
    void* aValues[2];                   // 0x00
};

struct EntryArray
{
    Entry* pData;                       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    EntryArray() : pData(0), nSize(0), nCapacity(0) {}
};

// The settings of an on/off member: also whether it is read only, hidden or transposed.
struct SwitchSettings : Settings
{
    bool aFlags[3];                     // 0x68
    EntryArray tEntries;                // 0x70

    explicit SwitchSettings(bool b6AIn) : Settings(&tEntries)
    {
        aFlags[2] = b6AIn;
        nFlags = 4;
    }
    SwitchSettings(const SwitchSettings& tOther);   // 0x0000000140F07850
    ~SwitchSettings();   // 0x0000000140F028E0
    // The same as the first constructor, with the fields cleared in the order of the out-of-line function.
    SwitchSettings(Late, const bool& bValue) : Settings(LATE, &tEntries)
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
        aFlags[2] = bValue;
        nFlags = 4;
    }

    // These settings joined with others, as a new object.
    SwitchSettings With(const Settings& tOther) const
    {
        SwitchSettings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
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
    NumberSettings(const NumberSettings& tOther);   // 0x0000000140F075D0
    ~NumberSettings();   // 0x00000001407EA2B0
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
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
    NumberSettings With(const NumberSettings& tOther) const
    {
        NumberSettings tResult(*this);
        sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tOther);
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
    IntSettings(const IntSettings& tOther);   // 0x0000000140F075D0
    ~IntSettings();   // 0x00000001407EA2B0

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
};

__forceinline MemberInfo* MemberInfo::ApplyHere(const IntSettings& tOther)
{
    IntSettings* pOwn = (IntSettings*)((char*)this + 0x40);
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
    int x, y, z, w;

    Vec4() {}
    explicit Vec4(int n) { int* p = &x; for (int i = 0; i < 4; i++) *p++ = n; }
    Vec4(int x_, int y_, int z_, int w_) { x = x_; y = y_; z = z_; w = w_; }
    Vec4(const Vec4& t) { for (int i = 0; i < 4; i++) (&x)[i] = (&t.x)[i]; }
};
struct Settings_140F803B0;
void sub_0000000140F803B0(Settings_140F803B0* pThis, Settings_140F803B0* pOther);   // 0x0000000140F803B0
struct Entries4
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
};

// The settings of a member of 4 numbers.
struct Vec4Fields : Settings
{
    Vec4 aLimits[3];                    // 0x68
    Entries4 tEntries;                  // 0x98

    Vec4Fields();   // 0x0000000140F5D2B0
};

// The same, with what can be done with them.
struct Vec4Settings : Vec4Fields
{
    Vec4Settings() {}
    Vec4Settings(int nWhich, const Vec4& tValue) : Vec4Settings()
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
    Vec4Settings(int x, int y, int z, int w) : Vec4Settings()
    {
        aLimits[2].x = x;
        aLimits[2].y = y;
        aLimits[2].z = z;
        aLimits[2].w = w;
        nFlags = 4;
    }
    Vec4Settings(const Vec4Settings& tOther);   // 0x0000000140F801A0
    ~Vec4Settings();   // 0x0000000140F5CFC0
    Vec4Settings With(const Vec4Settings& tOther) const
    {
        Vec4Settings tResult(*this);
        sub_0000000140F803B0((Settings_140F803B0*)&tResult, (Settings_140F803B0*)&tOther);
        return tResult;
    }
    // These settings joined with others, as a new object.
    Vec4Settings With(const Settings& tOther) const
    {
        Vec4Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
};

// The settings of a member of 4 numbers with its smallest value.
inline Vec4Settings LowestVec4(const Vec4& tValue)
{
    Vec4 tCopy(tValue);
    Vec4Settings tSettings;
    KEEP_PLACE(tValue);
    tSettings.aLimits[0] = tCopy;
    tSettings.nFlags = 1;
    return tSettings;
}

inline MemberInfo* MemberInfo::Apply(const Vec4Settings& tSettings)
{
    sub_0000000140F803B0((struct Settings_140F803B0*)((char*)this + 0x40), (struct Settings_140F803B0*)&tSettings);
    return this;
}


// The settings that hold a caption, built out of line.
// 0x0000000140F6BC30
static __declspec(noinline) Settings LateCaption(const char* szCaption)
{
    return Settings(szCaption);
}

// The settings of a number member that starts with a value, built out of line.
// 0x0000000140F6BE30
NumberSettings sub_0000000140F6BE30(const float& tValue);   // 0x0000000140F6BE30

// The settings of a number member with a smallest value, built out of line.
// 0x0000000140F6BE80
static __declspec(noinline) NumberSettings sub_0000000140F6BE80(const float& tValue)
{
    NumberSettings tSettings(LATE, 0, tValue);
    KEEP_PLACE(tValue);
    return tSettings;
}

// The settings joined with others of the same kind, as a new object.
// 0x0000000140F072B0
static __declspec(noinline) NumberSettings operator>>(const NumberSettings& tFirst, const NumberSettings& tSecond)
{
    NumberSettings tResult(tFirst);
    sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tSecond);
    return tResult;
}
// The same with settings that any member has.
// 0x0000000140F07210
static __declspec(noinline) NumberSettings operator<<(const NumberSettings& tFirst, const Settings& tSecond)
{
    NumberSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

// Two numbers of one value.
struct Vec2
{
    int x, y;

    Vec2() {}
    explicit Vec2(int n) { x = n; y = n; }
};
struct Settings_140F97A70;
void sub_0000000140F97A70(Settings_140F97A70* pThis, Settings_140F97A70* pOther);   // 0x0000000140F97A70
struct Entries2
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
};

// The settings of a member of two numbers.
struct Vec2Fields : Settings
{
    Vec2 aLimits[3];                    // 0x68
    Entries2 tEntries;                  // 0x80

    Vec2Fields();   // 0x0000000140F5D350
};

// The same, with what can be done with them.
struct Vec2Settings : Vec2Fields
{
    Vec2Settings() {}
    Vec2Settings(int nWhich, const Vec2& tValue) : Vec2Settings()
    {
        KEEP_PLACE(tValue);
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
    Vec2Settings(const Vec2Settings& tOther);   // 0x0000000140F97910
    ~Vec2Settings();   // 0x0000000140F5D010
    // These settings joined with others, as a new object.
    Vec2Settings With(const Settings& tOther) const
    {
        Vec2Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
    Vec2Settings With(const Vec2Settings& tOther) const
    {
        Vec2Settings tResult(*this);
        sub_0000000140F97A70((Settings_140F97A70*)&tResult, (Settings_140F97A70*)&tOther);
        return tResult;
    }
};

inline MemberInfo* MemberInfo::Apply(const Vec2Settings& tSettings)
{
    sub_0000000140F97A70((Settings_140F97A70*)((char*)this + 0x40), (Settings_140F97A70*)&tSettings);
    return this;
}

// The settings that hold the handler at +0x38, built out of line.
// 0x0000000140F5C310
Settings sub_0000000140F5C310(const Method& tMethod);   // 0x0000000140F5C310

// The settings that hold the handler at +0x08, built out of line.
// 0x0000000140F5C290
Settings sub_0000000140F5C290(const Method& tMethod);   // 0x0000000140F5C290

// The settings of an on/off member with its first value, built out of line.
// 0x0000000140F6BD30
SwitchSettings sub_0000000140F6BD30(const bool& bValue);   // 0x0000000140F6BD30

// The settings of an on/off member joined with settings that any member has, as a new object.
// 0x0000000140F07260
static __declspec(noinline) SwitchSettings operator->*(const SwitchSettings& tFirst, const Settings& tSecond)
{
    SwitchSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

// Registers the class with its reflected members.
// 0x0000000140F8E960
ClassInfo* sub_0000000140F8E960(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CProjectSettingsBudgets";
    pClass->nSize = 0xB8;
    pClass->szCategory = "Textures";
    AddFirst<Member_140F079B0>(pClass, "TextureBudgetsEnabled", pObject + 0x51)
        ->Apply(SwitchSettings(false).With(Settings((void*)sub_00000001400A8580)).With(Settings("")))
        ->sub_0000000140F5C530("TextureBudget_ResolutionMed", pObject + 0x54)
        ->Apply(Vec2Settings(2, Vec2(512)).With(Vec2Settings(0, Vec2(0))).With(Settings((Handler38*)sub_0000000140F91200)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any texture whose resolution is greater or equal to this value (in texels) will be shown in the editor as having a 'medium' cost")))
        ->sub_0000000140F5C530("TextureBudget_ResolutionHigh", pObject + 0x5C)
        ->Apply(Vec2Settings(2, Vec2(4096)).With(Vec2Settings(0, Vec2(0))).With(Settings((Handler38*)sub_0000000140F91200)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any texture whose resolution is greater or equal to this value (in texels) will be shown in the editor as having a 'high' cost")))
        ->Add<Member_140F07A50>("TextureBudget_MemoryMed", pObject + 0x64)
        ->Apply(NumberSettings(2, 1.0f).With(NumberSettings(0, 0.0f)).With(Settings((Handler38*)sub_0000000140F91200)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any texture whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'medium' cost")))
        ->Add<Member_140F07A50>("TextureBudget_MemoryHigh", pObject + 0x68)
        ->Apply(NumberSettings(2, 8.0f).With(NumberSettings(0, 0.0f)).With(Settings((Handler38*)sub_0000000140F91200)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any texture whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'high' cost")))
        ->Category("Meshes")
        ->Add<Member_140F079B0>("MeshBudgetsEnabled", pObject + 0x6C)
        ->Apply(SwitchSettings(false).With(Settings((void*)sub_00000001400A8580)).With(Settings("")))
        ->Add<IntMember>("MeshBudget_TrianglesMed", pObject + 0x70)
        ->sub_0000000140F072E0(IntSettings(2, 4000).With(Settings((Handler38*)sub_0000000140F91210)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any mesh whose triangle count is greater or equal to this value will be shown in the editor as having a 'medium' cost")))
        ->Add<IntMember>("MeshBudget_TrianglesHigh", pObject + 0x74)
        ->sub_0000000140F072E0(IntSettings(2, 15000).With(Settings((Handler38*)sub_0000000140F91210)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any mesh whose triangle count is greater or equal to this value will be shown in the editor as having a 'high' cost")))
        ->Add<Member_140F07A50>("MeshBudget_MemoryMed", pObject + 0x78)
        ->Apply(NumberSettings(2, 0.5f).With(NumberSettings(0, 0.0f)).With(Settings((Handler38*)sub_0000000140F91210)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any mesh whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'medium' cost")))
        ->Add<Member_140F07A50>("MeshBudget_MemoryHigh", pObject + 0x7C)
        ->Apply(NumberSettings(2, 4.0f).With(NumberSettings(0, 0.0f)).With(Settings((Handler38*)sub_0000000140F91210)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any mesh whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'high' cost")))
        ->Category("VectorFields")
        ->Add<Member_140F079B0>("VectorFieldBudgetsEnabled", pObject + 0x80)
        ->Apply(SwitchSettings(false).With(Settings((void*)sub_00000001400A8580)).With(Settings("")))
        ->sub_0000000140F5C6D0("VectorFieldBudget_ResolutionMed", pObject + 0x84)
        ->Apply(Vec4Settings(32, 32, 32, 16).With(LowestVec4(Vec4(0))).With(Settings((Handler38*)sub_0000000140F91220)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any vector-field whose resolution is greater or equal to this value (in voxels) will be shown in the editor as having a 'medium' cost")))
        ->sub_0000000140F5C6D0("VectorFieldBudget_ResolutionHigh", pObject + 0x94)
        ->Apply(Vec4Settings(65, 65, 65, 32).With(LowestVec4(Vec4(0))).With(Settings((Handler38*)sub_0000000140F91220)).With(Settings((void*)sub_00000001400A8580)).With(Settings("Any vector-field whose resolution is greater or equal to this value (in voxels) will be shown in the editor as having a 'high' cost")))
        ->Add<Member_140F07A50>("VectorFieldBudget_MemoryMed", pObject + 0xA4)
        ->sub_0000000140F07240(NumberSettings(2, 0.5f).With(NumberSettings(0, 0.0f)).With(Settings((Handler38*)sub_0000000140F91220)) << Settings((void*)sub_00000001400A8580) << LateCaption("Any vector-field whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'medium' cost"))
        ->sub_0000000140F07190("VectorFieldBudget_MemoryHigh", pObject + 0xA8)
        ->sub_0000000140F07240(sub_0000000140F6BE30(4.0f) >> sub_0000000140F6BE80(0.0f) << sub_0000000140F5C310(RawMethod((void*)sub_0000000140F91220)) << sub_0000000140F5C290(RawMethod((void*)sub_00000001400A8580)) << LateCaption("Any vector-field whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'high' cost"))
        ->Category("Effects")
        ->sub_0000000140F07110("EffectBudgetsEnabled", pObject + 0xAC)
        ->sub_0000000140F07290(sub_0000000140F6BD30(false) ->* sub_0000000140F5C290(RawMethod((void*)sub_00000001400A8580)) ->* LateCaption(""))
        ->sub_0000000140F07190("EffectBudget_MemoryMed", pObject + 0xB0)
        ->sub_0000000140F07240(sub_0000000140F6BE30(0.2f) >> sub_0000000140F6BE80(0.0f) << sub_0000000140F5C310(RawMethod((void*)sub_0000000140F91240)) << sub_0000000140F5C290(RawMethod((void*)sub_00000001400A8580)) << LateCaption("Any effect whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'medium' cost"))
        ->sub_0000000140F07190("EffectBudget_MemoryHigh", pObject + 0xB4)
        ->sub_0000000140F07240(sub_0000000140F6BE30(0.6f) >> sub_0000000140F6BE80(0.0f) << sub_0000000140F5C310(RawMethod((void*)sub_0000000140F91240)) << sub_0000000140F5C290(RawMethod((void*)sub_00000001400A8580)) << LateCaption("Any effect whose memory footprint is greater or equal to this value (in megabytes) will be shown in the editor as having a 'high' cost"));
    pClass->Finish(pObject);
    return pClass;
}
