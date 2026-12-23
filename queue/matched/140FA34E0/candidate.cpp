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

    MemberInfo* sub_00000001407E9B80(const char* szName, void* pValue);   // 0x00000001407E9B80
    MemberInfo* sub_0000000140F070F0(const struct Vec3Settings& tSettings);   // 0x0000000140F070F0
    MemberInfo* Apply(const struct Vec3Settings& tSettings);

    MemberInfo* sub_0000000140F06F30(const char* szName, void* pValue);   // 0x0000000140F06F30
    MemberInfo* sub_00000001407E9D10(const char* szName, void* pValue);   // 0x00000001407E9D10
    // Joins settings that any member has with this one's, out of line.
    MemberInfo* sub_00000001407E9B60(const struct Settings& tSettings);   // 0x00000001407E9B60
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

    // Names the category that the class's next members are listed under.
    MemberInfo* Category(const char* szNameIn)
    {
        pClass->szCategory = szNameIn;
        return this;
    }

    // The same for a member of 4 numbers, out of line.
    MemberInfo* sub_0000000140F7FF20(const struct Vec4Settings& tSettings);   // 0x0000000140F7FF20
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

    bool Update();   // 0x0000000140FA6720
};

struct Base_2
{
    int n00;
};

// The class described; only its member functions that the settings call are declared.
struct CParticleNodeSamplerData_Shape : Base_1, Base_2
{
    bool Notify();   // 0x0000000140FA6540
    bool Update();   // 0x0000000140FA6570
    bool sub_0000000140FA65A0();   // 0x0000000140FA65A0
    bool sub_0000000140FA65C0();   // 0x0000000140FA65C0
    bool sub_0000000140FA6650();   // 0x0000000140FA6650
    bool sub_0000000140FA6800();   // 0x0000000140FA6800
    bool sub_0000000140FA68C0();   // 0x0000000140FA68C0
    bool sub_0000000140FA6900();   // 0x0000000140FA6900
    bool sub_0000000140FA6950();   // 0x0000000140FA6950
    bool sub_0000000140FA69B0();   // 0x0000000140FA69B0
    bool sub_0000000140FA6A80();   // 0x0000000140FA6A80
    bool sub_0000000140FA6E50();   // 0x0000000140FA6E50
    bool sub_0000000140FA7000();   // 0x0000000140FA7000
    bool sub_0000000140FA7050();   // 0x0000000140FA7050
    bool sub_0000000140FA70A0();   // 0x0000000140FA70A0
    bool sub_0000000140FA70B0();   // 0x0000000140FA70B0
    bool sub_0000000140FA70D0();   // 0x0000000140FA70D0
    bool sub_0000000140FA70F0();   // 0x0000000140FA70F0
    bool sub_0000000140FA7110();   // 0x0000000140FA7110
    // Another function with the same code, which the original link put at the same address.
    bool sub_0000000140FA7110_2();   // 0x0000000140FA7110
    bool sub_0000000140FA7130();   // 0x0000000140FA7130
    bool sub_0000000140FA7150();   // 0x0000000140FA7150
};
typedef bool (CParticleNodeSamplerData_Shape::*MemberCall)();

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
    Handler(const Handler& x) { tClosure.CopyFrom(this, x.tClosure); }
    void operator=(const Handler& x) { tClosure.CopyFrom(this, x.tClosure); }
    void Clear() { tClosure.Clear(); }
    Handler(char* pOwner, MemberCall pfn) { Clear(); tClosure.Bind(pOwner, pfn); }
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
    return t1;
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

    Settings(Late, struct EntryArray* pEntries) : nFlags(0) { p60 = pEntries; }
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
    // The same as the first constructor, with the fields cleared in the order of the out-of-line function.
    SwitchSettings(Late, const bool& bValue) : Settings(LATE, &tEntries)
    {
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        aFlags[2] = bValue;
        nFlags = 4;
    }
};

enum Between { BETWEEN };

// The settings of a number member: its smallest and largest value and the step an editor changes it by.
struct NumberSettings : Settings
{
    float aLimits[3];                   // 0x68
    EntryArray tEntries;                // 0x78

    NumberSettings(const NumberSettings& tOther);   // 0x0000000140F075D0
    ~NumberSettings();   // 0x00000001407EA2B0
    // The same as the first constructor, with the fields cleared in the order of the out-of-line functions.
    NumberSettings(Late, const float& tSmallest, const float& tLargest) : Settings(LATE, &tEntries)
    {
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        aLimits[0] = tSmallest;
        aLimits[1] = tLargest;
        nFlags = 3;
    }
    NumberSettings(Late, int nWhich, const float& tValue) : Settings(LATE, &tEntries)
    {
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        aLimits[nWhich] = tValue;
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        nFlags = 1 << nWhich;
    }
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
    IntSettings(Late, int nWhich, const int& nValue) : Settings(LATE, &tEntries)
    {
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        aLimits[nWhich] = nValue;
        nFlags = 1 << nWhich;
    }
    __forceinline IntSettings(Late, const char* szName, const int& nValue) : Settings(&tEntries)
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

// The settings that hold the handler at +0x38.
__forceinline Settings LateHandler38(const MemberMethod& tMethod) { return Settings(HANDLER38, tMethod.pfn); }

// The settings that hold the handler at +0x08.
__forceinline Settings LateHandler08(const MemberMethod& tMethod) { return Settings(HANDLER08, tMethod.pfn); }

// The settings that hold the kind of the member's value.
__forceinline Settings LateKind(int nKind)
{
    Settings tSettings;
    tSettings.n50 = nKind;
    tSettings.nFlags |= 8;
    return tSettings;
}

// The settings of an on/off member, built out of line.
// 0x0000000140F6BD30
static __declspec(noinline) SwitchSettings sub_0000000140F6BD30(const bool& bValue)
{
    return SwitchSettings(LATE, bValue);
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

// 3 numbers of one value.
struct Vec3
{
    float x, y, z;

    explicit Vec3(float f) { x = f; y = f; z = f; }
};
struct Settings_140F07C20;
void sub_0000000140F07C20(Settings_140F07C20* pThis, Settings_140F07C20* pOther);   // 0x0000000140F07C20
struct Entries3
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    Entries3(const Entries3& tOther);   // 0x0000000140F07730
    __forceinline ~Entries3()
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

// The smallest and the largest value.
struct Limits3
{
    Vec3 a[2];
};

// The settings of a member of 3 numbers.
struct Vec3Settings : Settings
{
    Limits3 tLimits;                    // 0x68
    Vec3 tStart;                        // 0x80
    Entries3 tEntries;                  // 0x90

    Vec3Settings();   // 0x0000000140F07F10
    explicit Vec3Settings(const Vec3& tStartIn) : Vec3Settings()
    {
        tStart = tStartIn;
        nFlags = 4;
    }
};

// The settings of a member joined with others, as a new object.
// In a namespace only so that its address stays apart from the other operator<<.
namespace threeNumbers
{
    static Vec3Settings operator<<(const Vec3Settings& tFirst, const Settings& tSecond);
}
using threeNumbers::operator<<;

// 0x0000000140F07000
__declspec(noinline) Vec3Settings threeNumbers::operator<<(const Vec3Settings& tFirst, const Settings& tSecond)
{
    Vec3Settings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

inline MemberInfo* MemberInfo::Apply(const Vec3Settings& tSettings)
{
    sub_0000000140F07C20((struct Settings_140F07C20*)((char*)this + 0x40), (struct Settings_140F07C20*)&tSettings);
    return this;
}

extern const Vec3 g_0000000141D38150;   // 0x0000000141D38150
// The settings of a member of 3 numbers that starts with a value.
// 0x0000000140F6BF30
static __declspec(noinline) Vec3Settings sub_0000000140F6BF30(const Vec3& tValue)
{
    return Vec3Settings(tValue);
}

// The settings of a member that isn't shown.
__forceinline Settings LateHidden()
{
    Settings tSettings;
    tSettings.nFlags |= 0x20;
    return tSettings;
}

// In namespaces only so that their addresses stay apart from that of the other operator>>.
namespace onOff
{
    static SwitchSettings operator>>(const SwitchSettings& tFirst, const Settings& tSecond);   // 0x0000000140F07260
    static __declspec(noinline) SwitchSettings operator>>(const SwitchSettings& tFirst, const Settings& tSecond)
    {
        SwitchSettings tResult(tFirst);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
        return tResult;
    }
}
using onOff::operator>>;
namespace any
{
    static Settings operator>>(const Settings& tFirst, const Settings& tSecond);   // 0x00000001407EECD0
    static __declspec(noinline) Settings operator>>(const Settings& tFirst, const Settings& tSecond)
    {
        Settings tResult(tFirst);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
        return tResult;
    }
}
using any::operator>>;
// The same out of line: further down the function the compiler no longer put them in place.
Settings sub_0000000140F5C290(MemberMethod tMethod);   // 0x0000000140F5C290
// iblis: differs the recorded body names the two halves of the member function pointer; here it gets the pointer itself, and the settings are returned by value
Settings sub_0000000140F5C310(MemberMethod tMethod);   // 0x0000000140F5C310
// iblis: differs the recorded body names the two halves of the member function pointer; here it gets the pointer itself, and the settings are returned by value

// 0x0000000140F6BC70
static __declspec(noinline) Settings sub_0000000140F6BC70(int nKind)
{
    Settings tSettings;
    tSettings.n50 = nKind;
    tSettings.nFlags |= 8;
    return tSettings;
}

// 0x0000000140F6BC30
static __declspec(noinline) Settings sub_0000000140F6BC30(const char* szCaption)
{
    return Settings(szCaption);
}

// 0x0000000140F6BE30
static __declspec(noinline) NumberSettings sub_0000000140F6BE30(const float& tValue)
{
    return NumberSettings(LATE, 2, tValue);
}

// 0x0000000140F6BE80
static __declspec(noinline) NumberSettings sub_0000000140F6BE80(const float& tValue)
{
    return NumberSettings(LATE, 0, tValue);
}

// 0x0000000140F6BED0
static __declspec(noinline) NumberSettings sub_0000000140F6BED0(const float& tSmallest, const float& tLargest)
{
    return NumberSettings(LATE, tSmallest, tLargest);
}

// 0x0000000140F6BD90
static __declspec(noinline) IntSettings sub_0000000140F6BD90(const int& nValue)
{
    return IntSettings(LATE, 2, nValue);
}

// 0x0000000140F6BDE0
static __declspec(noinline) IntSettings sub_0000000140F6BDE0(const int& nValue)
{
    return IntSettings(LATE, 0, nValue);
}

// 0x0000000140F69800
static __declspec(noinline) IntSettings sub_0000000140F69800(const char* szName, const int& nValue)
{
    return IntSettings(LATE, szName, nValue);
}

// 0x0000000140F072B0
static __declspec(noinline) IntSettings operator>>(const IntSettings& tFirst, const IntSettings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tSecond);
    return tResult;
}

// 0x0000000140F07210
static __declspec(noinline) IntSettings operator->*(const IntSettings& tFirst, const Settings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

// Registers the class with its reflected members.
// 0x0000000140FA34E0
ClassInfo* sub_0000000140FA34E0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodeSamplerData_Shape";
    pClass->nSize = 0x248;
    pClass->szCategory = "Shape";
    AddFirst<IntMember>(pClass, "SampleDimensionality", pObject + 0x1B4)
        ->sub_0000000140F072E0(IntSettings(2, 2) << IntSettings("Vertex", 1) << IntSettings("Surface", 2) << IntSettings("Volume", 3) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA65A0)) << LateCaption("Vertex : samples at discrete vertices, if applicable\nSurface : samples on the shape surface\nVolume : samples within the shape's volume"))
        ->sub_00000001407E9D10("ShapeType", pObject + 0x1B8)
        ->ApplyHere(IntSettings(2, 0) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA65C0)) << IntSettings("BOX", 0) << IntSettings("SPHERE", 1) << IntSettings("COMPLEX_ELLIPSOID", 2) << IntSettings("CYLINDER", 3) << IntSettings("CAPSULE", 4) << IntSettings("CONE", 5) << IntSettings("MESH", 6) << LateCaption("Type of the shape"))
        ->sub_0000000140F06F30("BoxDimensions", pObject + 0x1BC)
        ->Apply(Vec3Settings(Vec3(0.5f)) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA6650)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA70A0)) << LateKind(20) << LateCaption("Dimension of the X, Y, and Z sides of the box"))
        ->Add<Member_140F07A50>("Radius", pObject + 0x1C8)
        ->Apply(sub_0000000140F6BE30(1.0f) << sub_0000000140F6BE80(0.0f) << LateHandler08(MemberMethod(&Base_1::Update)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA70B0)) << LateCaption("Radius"))
        ->Add<Member_140F07A50>("InnerRadius", pObject + 0x1D0)
        ->Apply(sub_0000000140F6BE30(0.0f) << sub_0000000140F6BE80(0.0f) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA6800)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA70D0)) << LateCaption("Radius of the inner shell"))
        ->Add<Member_140F07A50>("NormalizedInnerRadius", pObject + 0x1D4)
        ->Apply(sub_0000000140F6BE30(0.0f) << sub_0000000140F6BED0(0.0f, 1.0f) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA68C0)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA70D0)) << LateKind(22) << LateHidden() << LateCaption("Radius of the inner shell, as a fraction of the outer radius"))
        ->Add<Member_140F07A50>("Height", pObject + 0x1CC)
        ->Apply(sub_0000000140F6BE30(0.0f) << sub_0000000140F6BE80(0.0f) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA6900)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA70F0)) << LateCaption("Height"))
        ->Add<Member_140F079B0>("Hemisphere", pObject + 0x1D8)
        ->Apply(SwitchSettings(false) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA6950)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7110)) << LateCaption("If enabled, will sample the vertically-aligned hemisphere instead of the full sphere"))
        ->sub_0000000140F06F30("NonUniformScale", pObject + 0x1DC)
        ->Apply(Vec3Settings(Vec3(1.0f)) << LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA69B0)) << LateHandler38(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7110_2)) << LateKind(20) << LateCaption("Scale along the X, Y, and Z axes"))
        ->Add<StringMember>("MeshResource", pObject + 0x1E8)
        ->sub_00000001407E9B60(LateKind(6) >> LateHandler08(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA6E50)) >> sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7130)) >> sub_0000000140F6BC30("Path to the mesh resource"))
        ->sub_0000000140F06F30("MeshScale", pObject + 0x1F0)
        ->sub_0000000140F070F0(sub_0000000140F6BF30(Vec3(1.0f)) << sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA6A80)) << sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7130)) << sub_0000000140F6BC70(20) << sub_0000000140F6BC30("Scale along the X, Y, and Z axes"))
        ->sub_00000001407E9B80("MeshSamplingMode", pObject + 0x1FC)
        ->sub_0000000140F072E0(((((((sub_0000000140F6BD90(1) ->* sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7050))) >> sub_0000000140F69800("Fast", 0)) >> sub_0000000140F69800("Uniform", 1)) >> sub_0000000140F69800("Weighted", 2)) ->* sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7130))) ->* sub_0000000140F6BC30("Fast : does a naive sampling with constant triangle sampling density.\nUniform : does an uniform sampling with constant surface or volume sampling density.\nWeighted : uses vertex-colors to weight the sampling probability. See the 'DensityColorStream' and 'DensityChannel' properties")))
        ->sub_00000001407E9B80("SubMeshIndex", pObject + 0x200)
        ->sub_0000000140F072E0(((((sub_0000000140F6BD90(0) >> sub_0000000140F6BDE0(0)) ->* sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA6E50))) ->* sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7130))) ->* sub_0000000140F6BC30("If the mesh resource contains multiple submeshes, index of the sub-mesh to sample.\n(use a shape collection or multiple shape samplers if you want to sample multiple submeshes)")))
        ->sub_00000001407E9B80("DefaultUvStream", pObject + 0x204)
        ->sub_0000000140F072E0(((((sub_0000000140F6BD90(0) >> sub_0000000140F6BDE0(0)) ->* sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7000))) ->* sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7130))) ->* sub_0000000140F6BC30("If the mesh resource contains multiple UV streams, index of the stream to sample when calling 'sampleTexcoord' in a script.")))
        ->sub_00000001407E9B80("DefaultColorStream", pObject + 0x208)
        ->sub_0000000140F072E0(((((sub_0000000140F6BD90(0) >> sub_0000000140F6BDE0(0)) ->* sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7000))) ->* sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7130))) ->* sub_0000000140F6BC30("If the mesh resource contains multiple Color streams, index of the stream to sample when calling 'sampleColor' in a script.")))
        ->sub_00000001407E9B80("DensityColorStream", pObject + 0x20C)
        ->sub_0000000140F072E0(((((sub_0000000140F6BD90(0) >> sub_0000000140F6BDE0(0)) ->* sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7050))) ->* sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7150))) ->* sub_0000000140F6BC30("ID of the color stream to be used as a sampling density/probability weight.\nDefault: 0 (first color channel)")))
        ->sub_00000001407E9B80("DensityChannel", pObject + 0x210)
        ->sub_0000000140F072E0((((((((sub_0000000140F6BD90(0) >> sub_0000000140F69800("Red", 0)) >> sub_0000000140F69800("Green", 1)) >> sub_0000000140F69800("Blue", 2)) >> sub_0000000140F69800("Alpha", 3)) ->* sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7050))) ->* sub_0000000140F5C310(MemberMethod(&CParticleNodeSamplerData_Shape::sub_0000000140FA7150))) ->* sub_0000000140F6BC30("Specifies which RGBA channel to use in the color stream to weight sampling density.")))
        ->Category("Localization")
        ->sub_0000000140F07110("TransformTranslate", pObject + 0x214)
        ->sub_0000000140F07290((sub_0000000140F6BD30(true) >> sub_0000000140F6BC30("If deactivated, the sampled properties will not inherit the shape's translations")))
        ->sub_0000000140F07110("TransformRotate", pObject + 0x215)
        ->sub_0000000140F07290((sub_0000000140F6BD30(true) >> sub_0000000140F6BC30("If deactivated, the sampled properties will not inherit the shape's rotations")))
        ->sub_0000000140F06F30("Position", pObject + 0x198)
        ->sub_0000000140F070F0(sub_0000000140F6BF30(g_0000000141D38150) << sub_0000000140F6BC70(18) << sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::Notify)) << sub_0000000140F6BC30("Entity position in the parent entity coordinate space"))
        ->sub_0000000140F06F30("Orientation", pObject + 0x1A4)
        ->sub_0000000140F070F0(sub_0000000140F6BF30(g_0000000141D38150) << sub_0000000140F5C290(MemberMethod(&CParticleNodeSamplerData_Shape::Update)) << sub_0000000140F6BC70(18) << sub_0000000140F6BC30("Entity orientation in euler angles (degrees) in the parent entity coordinate space"));
    pClass->Finish(pObject);
    return pClass;
}
