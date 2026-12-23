// iblis: std:c++17
typedef void* (*Alloc_141DE7268)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141DE7268 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

typedef void (*Free_141DE7278)(void* pMemory, int nFlags);
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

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

// Not original: gives a value its own stack place, as in the original, by keeping its address in a local for a moment.
// No code comes from it, and the form the original used is unknown. Used in 3 places here: the smallest value of a number, of
// two numbers and of four (the first value of two numbers goes through the same line).
#define KEEP_PLACE(tValue)      \
    const void* apPlace[1];     \
    apPlace[0] = &tValue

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
};

struct Settings_140F07AF0;
void sub_0000000140F07AF0(Settings_140F07AF0* pThis, Settings_140F07AF0* pOther);   // 0x0000000140F07AF0

// A name for one value of a member.
struct Entry
{
    const char* szName;                 // 0x00
    int nValue;                         // 0x08

    Entry(const char* szNameIn, int nValueIn) : szName(szNameIn), nValue(nValueIn) {}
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

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);
        return this;
    }

    MemberInfo* sub_0000000140F5C530(const char* szName, void* pValue);   // 0x0000000140F5C530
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

    // Joins the settings of a member of two numbers with this one's.
    MemberInfo* Apply(const struct Vec2Settings& tSettings);
    MemberInfo* Apply(const struct TextSettings& tSettings);
    // The same for a member of 4 numbers, out of line.
    MemberInfo* sub_0000000140F7FF20(const struct Vec4Settings& tSettings);   // 0x0000000140F7FF20
    MemberInfo* sub_0000000140F5C460(const char* szName, void* pValue);   // 0x0000000140F5C460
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
// The class has more than one base, so a pointer to one of its member functions also holds an adjustment.
struct Base_1
{
    int n00;
};

struct Base_2
{
    int n00;
};

// The class described; only its member functions that the settings call are declared.
struct CParticleNodeSamplerData_Texture : Base_1, Base_2
{
    bool sub_0000000140F9A8B0();   // 0x0000000140F9A8B0
    bool sub_0000000140F9A8D0();   // 0x0000000140F9A8D0
    bool sub_0000000140F9A8F0();   // 0x0000000140F9A8F0
    bool sub_0000000140F9B840();   // 0x0000000140F9B840
    bool sub_0000000140F9B850();   // 0x0000000140F9B850
    bool sub_0000000140F9B870();   // 0x0000000140F9B870
    bool sub_0000000140F9B890();   // 0x0000000140F9B890
    bool sub_0000000140F9B8B0();   // 0x0000000140F9B8B0
};
typedef bool (CParticleNodeSamplerData_Texture::*MemberCall)();

// A pointer to a member function as the settings take it.
struct MemberMethod
{
    MemberCall pfn;

    MemberMethod(MemberCall pfnIn) : pfn(pfnIn) {}
};

// A pointer to a member function, taken apart: where the function is and what is added to the object it is called on.
union CallParts
{
    MemberCall pfn;
    struct
    {
        void* pfnCall;
        int nAdjust;
    } s;
};

// The object that the function is called on.
inline void* ObjectOf(char* pOwner, MemberCall pfn)
{
    CallParts u;
    u.pfn = pfn;
    return sub_00000001403264A0(pOwner + u.s.nAdjust);
}

// Where the function is.
inline void* FunctionOf(MemberCall pfn)
{
    CallParts u;
    u.pfn = pfn;
    return u.s.pfnCall;
}

// Where a call goes: the object and the function.
struct DelegateMemento
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08

    DelegateMemento() : pObject(0), pfnCall(0) {}
    void Clear() { pObject = 0; pfnCall = 0; }
    void SetMementoFrom(const DelegateMemento& tRight)
    {
        pfnCall = tRight.pfnCall;
        pObject = tRight.pObject;
    }
};

struct ClosurePtr : DelegateMemento
{
    template <class T> void CopyFrom(T*, const DelegateMemento& tRight) { SetMementoFrom(tRight); }
    void Bind(char* pOwner, MemberCall pfn)
    {
        void* pResult = ObjectOf(pOwner, pfn);
        pfnCall = FunctionOf(pfn);
        pObject = pResult;
    }
};

struct Handler
{
    ClosurePtr tClosure;

    Handler() {}
    Handler(const Handler& x) { Clear(); tClosure.CopyFrom(this, x.tClosure); }
    void operator=(const Handler& x) { tClosure.CopyFrom(this, x.tClosure); }
    void Clear() { tClosure.Clear(); }
    Handler(char* pOwner, MemberCall pfn) { Clear(); Bind(pOwner, pfn); }
    void Bind(char* pOwner, MemberCall pfn) { tClosure.Bind(pOwner, pfn); }
};

enum Late { LATE };

enum Handler08Tag { HANDLER08 };

enum Handler38Tag { HANDLER38 };

// A handler for a member function. How many steps the original has here isn't known: they leave no code, but they count towards
// the size at which the compiler gives every settings object a place of its own.
inline Handler MakeHandler(char* pOwner, MemberCall pfn)
{
    Handler t0 = Handler(pOwner, pfn);
    Handler t1;
    t1 = t0;
    Handler t2;
    t2 = t1;
    return t2;
}
inline Handler PassHandler(Handler t) { return t; }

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

    __forceinline Settings() : nFlags(0)
    {
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = 0;
    }

    explicit __forceinline Settings(struct EntryArray* pEntries) : nFlags(0)
    {
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = pEntries;
    }

    explicit __forceinline Settings(const char* szCaptionIn) : nFlags(0)
    {
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        p48 = 0;
        n50 = 0;
        p60 = 0;
        szCaption = szCaptionIn;
    }

    __forceinline Settings(Handler38Tag, MemberCall pfn) : nFlags(0)
    {
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = 0;
        tHandler38 = PassHandler(MakeHandler(0, pfn));
    }

    __forceinline Settings(Handler08Tag, MemberCall pfn) : nFlags(0)
    {
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = 0;
        tHandler08 = PassHandler(MakeHandler(0, pfn));
    }
};

struct Array_140816520;
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520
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
    __forceinline int PushBack(const Entry& tEntry)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNeeded = nIndex + 1;
            unsigned int nNew = Grown(nNeeded);
            if (nNew < nNeeded)
                return -1;
            if (!sub_0000000140816520((Array_140816520*)this, nNew))
                return -1;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
        {
            // One element, through the loop that also copies several.
            const Entry* pFrom = &tEntry;
            const Entry* pEnd = pFrom + 1;
            Entry* pTo = (Entry*)pSlot;
            for (; pFrom < pEnd; ++pFrom, ++pTo)
                new (pTo) Entry(*pFrom);
        }
        return nIndex;
    }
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
};

enum Between { BETWEEN };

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
    NumberSettings(Between, float tSmallest, float tLargest) : Settings(&tEntries) { aLimits[0] = tSmallest; aLimits[1] = tLargest; nFlags = 3; }
    NumberSettings(const NumberSettings& tOther);   // 0x0000000140F075D0
    ~NumberSettings();   // 0x00000001407EA2B0
};

// The same for a whole number.
struct IntSettings : Settings
{
    int aLimits[3];                     // 0x68
    EntryArray tEntries;                // 0x78

    IntSettings(int nWhich, int nValue) : Settings(&tEntries)
    {
        aLimits[nWhich] = nValue;
        nFlags = 1 << nWhich;
    }
    __forceinline IntSettings(const char* szName, int nValue) : Settings(&tEntries)
    {
        tEntries.PushBack(Entry(szName, nValue));
    }
    IntSettings(const IntSettings& tOther);   // 0x0000000140F075D0
    ~IntSettings();   // 0x00000001407EA2B0

    // Joins other settings of the same kind with these.
    __forceinline void Join(const IntSettings& tOther)
    {
        unsigned int nCount = tOther.tEntries.nSize;
        if (nCount)
        {
            EntryArray& tMine = tEntries;
            unsigned int nTotal = tMine.nSize + nCount;
            if (nTotal > tMine.nCapacity)
                sub_0000000140816520((Array_140816520*)&tMine, nTotal);
            for (unsigned int i = 0; i < nCount; ++i)
            {
                const Entry& tFrom = tOther.tEntries.pData[i];
                Entry tEntry(tFrom.szName, tFrom.nValue);
                tMine.PushBack(tEntry);
            }
        }
        if (tOther.nFlags & 4)
            aLimits[2] = tOther.aLimits[2];
        if (tOther.nFlags & 1)
            aLimits[0] = tOther.aLimits[0];
        if (tOther.nFlags & 2)
            aLimits[1] = tOther.aLimits[1];
        sub_00000001407EED70((Settings_1407EED70*)this, (const Settings_1407EED70*)&tOther);
    }
};

__forceinline MemberInfo* MemberInfo::ApplyHere(const IntSettings& tOther)
{
    ((IntSettings*)((char*)this + 0x40))->Join(tOther);
    return this;
}

// 4 numbers of one value.
struct Vec4
{
    int x, y, z, w;
};
struct Settings_140F803B0;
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
    ~Vec4Settings();   // 0x0000000140F5CFC0
};

struct TextRef
{
    void* pData;                        // 0x00
};

// The settings of a text member: its limits, the text it starts with and named values.
struct TextSettings : Settings
{
    TextRef aLimits[3];                 // 0x68: the smallest, the largest and the one it starts with
    void* pEntries;                     // 0x80
    unsigned int nEntries;              // 0x88
    unsigned int nCapacity;             // 0x8C

    TextSettings();   // 0x00000001407EA790
    // Tells pfnCall of the changes; the object it is called on is none.
    explicit TextSettings(MemberCall pfn) : TextSettings() { tHandler18 = MakeHandler(0, pfn); }
    ~TextSettings();   // 0x00000001407E9E90
};
// These settings joined with others, as a new object.
TextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond);   // 0x0000000140F696D0
// iblis: differs the recorded body writes the settings through its first parameter; here they are returned by value, which passes the same registers
struct Settings_140F69BA0;
void sub_0000000140F69BA0(Settings_140F69BA0* pThis, Settings_140F69BA0* pOther);   // 0x0000000140F69BA0
inline MemberInfo* MemberInfo::Apply(const TextSettings& tSettings)
{
    sub_0000000140F69BA0((Settings_140F69BA0*)((char*)this + 0x40), (Settings_140F69BA0*)&tSettings);
    return this;
}

// The settings that hold a caption.
__forceinline Settings LateCaption(const char* szCaption)
{
    return Settings(szCaption);
}

// The settings joined with settings that any member has, as a new object.
__forceinline IntSettings operator<<(const IntSettings& tFirst, const Settings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

// Two numbers of one value.
struct Vec2
{
    int x, y;

    explicit Vec2(int n) { int* p = &x; for (int i = 0; i < 2; i++) *p++ = n; }
};
struct Settings_140F97A70;
void sub_0000000140F97A70(Settings_140F97A70* pThis, Settings_140F97A70* pOther);   // 0x0000000140F97A70
struct Entries2
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
};

// Two numbers in an array.
struct Vec2Array
{
    int a[2];

    explicit Vec2Array(int n) { a[0] = n; a[1] = n; }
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
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
    Vec2Settings(Between, const Vec2Array& tSmallest, const Vec2Array& tLargest) : Vec2Settings()
    {
        aLimits[0] = *(const Vec2*)&tSmallest;
        aLimits[1] = *(const Vec2*)&tLargest;
        nFlags = 3;
    }
    Vec2Settings(const Vec2Settings& tOther);   // 0x0000000140F97910
    ~Vec2Settings();   // 0x0000000140F5D010
};

inline MemberInfo* MemberInfo::Apply(const Vec2Settings& tSettings)
{
    sub_0000000140F97A70((Settings_140F97A70*)((char*)this + 0x40), (Settings_140F97A70*)&tSettings);
    return this;
}

// The settings that hold the handler at +0x38.
__forceinline Settings LateHandler38(const MemberMethod& tMethod) { return Settings(HANDLER38, tMethod.pfn); }

// The settings that hold the handler at +0x08.
__forceinline Settings LateHandler08(const MemberMethod& tMethod) { return Settings(HANDLER08, tMethod.pfn); }

// 4 numbers with a fraction.
struct FloatVec4
{
    float x, y, z, w;

    explicit FloatVec4(float f) { x = f; y = f; z = f; w = f; }
    FloatVec4(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
};

// The settings of a member of 4 numbers with the values it starts with and with its smallest values, built out of line.
Vec4Settings sub_0000000140F6BF70(const FloatVec4& tValue);   // 0x0000000140F6BF70
// iblis: differs the recorded body writes the settings through its first parameter; here they are returned by value, which passes the same registers
Vec4Settings sub_0000000140F6BFB0(const FloatVec4& tValue);   // 0x0000000140F6BFB0
// iblis: differs the recorded body writes the settings through its first parameter; here they are returned by value, which passes the same registers

// The settings that hold the kind of the member's value.
__forceinline Settings LateKind(int nKind)
{
    Settings tSettings;
    tSettings.n50 = nKind;
    tSettings.nFlags |= 8;
    return tSettings;
}

// Two groups of settings that any member has, joined as a new object.
__forceinline Settings operator<<(const Settings& tFirst, const Settings& tSecond)
{
    Settings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

// The settings of an on/off member joined with settings that any member has, as a new object.
__forceinline SwitchSettings operator<<(const SwitchSettings& tFirst, const Settings& tSecond)
{
    SwitchSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

__forceinline IntSettings operator<<(const IntSettings& tFirst, const IntSettings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tSecond);
    return tResult;
}

__forceinline Vec2Settings operator<<(const Vec2Settings& tFirst, const Settings& tSecond)
{
    Vec2Settings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

__forceinline Vec2Settings operator<<(const Vec2Settings& tFirst, const Vec2Settings& tSecond)
{
    Vec2Settings tResult(tFirst);
    sub_0000000140F97A70((Settings_140F97A70*)&tResult, (Settings_140F97A70*)&tSecond);
    return tResult;
}

__forceinline NumberSettings operator<<(const NumberSettings& tFirst, const Settings& tSecond)
{
    NumberSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

__forceinline NumberSettings operator<<(const NumberSettings& tFirst, const NumberSettings& tSecond)
{
    NumberSettings tResult(tFirst);
    sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tSecond);
    return tResult;
}

// In a namespace only so that its address stays apart from that of the other operator>> below.
namespace fourNumbers
{
    Vec4Settings operator>>(const Vec4Settings& tFirst, const Vec4Settings& tSecond);   // 0x0000000140F9C150
}
using fourNumbers::operator>>;
Vec4Settings operator->*(const Vec4Settings& tFirst, const Settings& tSecond);   // 0x0000000140F7FEF0
// iblis: differs the recorded body writes the settings through its first parameter; here they are returned by value, which passes the same registers
// The same out of line: further down the function the compiler no longer put them in place.
Settings sub_0000000140F5C290(const MemberMethod& tMethod);   // 0x0000000140F5C290
// iblis: differs the recorded body names the two halves of the member function pointer; here it gets the pointer itself, and the settings are returned by value
Settings sub_0000000140F5C310(const MemberMethod& tMethod);   // 0x0000000140F5C310
// iblis: differs the recorded body names the two halves of the member function pointer; here it gets the pointer itself, and the settings are returned by value

// 0x0000000140F6BC30
static __declspec(noinline) Settings sub_0000000140F6BC30(const char* szCaption)
{
    return Settings(szCaption);
}

// 0x0000000140F07210
static __declspec(noinline) IntSettings operator>>(const IntSettings& tFirst, const Settings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

// Registers the class with its reflected members.
// 0x0000000140F97FE0
ClassInfo* sub_0000000140F97FE0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodeSamplerData_Texture";
    pClass->nSize = 0x1F8;
    pClass->szCategory = "Image";
    AddFirst<StringMember>(pClass, "TextureResource", pObject + 0x148)
        ->Apply(TextSettings(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8B0) << LateKind(2) << LateCaption("Path of the texture to be used, relative to the root of the project."))
        ->Add<IntMember>("AtlasSource", pObject + 0x150)
        ->ApplyHere(IntSettings(2, 0) << IntSettings("Procedural", 0) << IntSettings("External", 1) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8D0)) << LateCaption("Specifies where the sampler fetches the atlas/sub-UV data<ul><li><c>Procedural</c>: atlas is defined by an <c>u*v</c> tile count</li><li><c>External</c>: sampler will load an external atlas definition file (.pkat)</li></ul>"))
        ->sub_0000000140F5C530("AtlasSubdiv", pObject + 0x154)
        ->Apply(Vec2Settings(2, Vec2(1)) << Vec2Settings(BETWEEN, Vec2Array(1), Vec2Array(0x4000)) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8D0)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9B8B0)) << LateCaption("Number of sub-rectangles in the atlas, along each UV dimension."))
        ->Add<StringMember>("AtlasDefinition", pObject + 0x160)
        ->Apply(LateKind(3) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8D0)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9B890)) << LateCaption("Optional path to a texture atlas file, relative to the root of the project.\nIf a path is specified, will allow to sample sub-frames of the image independently,\nlike in billboard renderers."))
        ->Add<IntMember>("OutputType", pObject + 0x168)
        ->sub_0000000140F072E0(IntSettings(2, 4) << IntSettings("float", 1) << IntSettings("float4", 4) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8B0)) << LateCaption("Determines if the sampler will sample the texture as an rgba or grayscale texture.<ul><li><c>float</c>: will sample as grayscale, the <c>sample</c> script function will return a <c>float</c></li><li><c>float4</c>: will sample as RGBA, the <c>sample</c> script function will return a <c>float4</c></li></ul>"))
        ->Add<Member_140F079B0>("SampleRawValues", pObject + 0x16C)
        ->Apply(SwitchSettings(true) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8F0)) << LateCaption("If enabled, tells the image sampler to not perform any runtime conversions and to sample the raw texel data from the source texture.\nEnable this if you want minimal runtime memory and performance overhead when loading the effect.\nIf enabled, and <c>OutputType</c> is <c>float</c>, will map the 'red' channel of the texture."))
        ->Add<IntMember>("SourceGamma", pObject + 0x170)
        ->sub_0000000140F072E0(IntSettings(2, 0) << IntSettings("Auto", 0) << IntSettings("Linear", 1) << IntSettings("sRGB", 2) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8F0)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9B870)) << LateCaption("Gamma-space of the source texture.\nSome texture formats explicitly encode the gamma-space, some others don't.\nUsing <c>Auto</c> tells the runtime to do its best and use the texture format specified in the texture, if any.\nSetting it explicitly to <c>Linear</c> or <c>sRGB</c> allows you to override that and reinterpret the raw texels."))
        ->Add<IntMember>("OutputGamma", pObject + 0x174)
        ->sub_0000000140F072E0(IntSettings(2, 1) << IntSettings("Linear", 1) << IntSettings("sRGB", 2) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8F0)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9B870)) << LateCaption("Gamma-space you want the sampled values to be in.\nIf you plan on assigning the texels to color values, and your lighting-pipeline is gamma-correct / in linear space, use <c>Linear</c>.\nOtherwise, use <c>sRGB</c> to get the values in sRGB space."))
        ->Add<Member_140F07A50>("DensityPower", pObject + 0x178)
        ->Apply(NumberSettings(2, 1.0f) << NumberSettings(BETWEEN, 1e-08f, 100000000.0f) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8F0)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9B840)) << LateCaption("Densities will be exponentiated with this value. It allows to quickly change the perceived \"contrast\" of the density map."))
        ->Add<IntMember>("DensitySrc", pObject + 0x17C)
        ->sub_0000000140F072E0(IntSettings(2, 4) << IntSettings("Red", 0) << IntSettings("Green", 1) << IntSettings("Blue", 2) << IntSettings("Alpha", 3) << IntSettings("RGBA_Average", 4) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8F0)) >> LateHandler38(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9B840)) >> sub_0000000140F6BC30("The density map will be built from the selected channel."))
        ->sub_0000000140F5C460("DensityRGBAWeights", pObject + 0x180)
        ->sub_0000000140F7FF20((sub_0000000140F6BF70(FloatVec4(0.212671f, 0.71516f, 0.072169f, 0.0f)) >> sub_0000000140F6BFB0(FloatVec4(0.0f))) ->* sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9A8F0)) ->* sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Texture::sub_0000000140F9B850)) ->* sub_0000000140F6BC30("if <c>DensitySrc</c> is set to <c>RGBA_Average</c>, these are the weights used for averaging.\nThey will be renormalized to 1 automatically."));
    pClass->Finish(pObject);
    return pClass;
}
