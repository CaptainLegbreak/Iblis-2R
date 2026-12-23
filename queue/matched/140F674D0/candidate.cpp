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

    // The same for a member that follows another.
    __forceinline MemberInfo(int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
    {
        pVtbl = g_00000001417320E0;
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

    // Joins the settings of a member that holds a list of references with this one's.
    MemberInfo* Apply(const struct PinSettings& tSettings);
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct Member_140F5D060 : MemberInfo
{
    char aUnk40[0x168];                  // 0x40

    Member_140F5D060(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F5D060
};

struct Member_140F079B0 : MemberInfo
{
    char aUnk40[0x80];                  // 0x40

    Member_140F079B0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F079B0
};

struct IntMember : MemberInfo
{
    char aUnk40[0x88];                  // 0x40

    IntMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA550
};

struct Member_140F69A60 : MemberInfo
{
    char aUnk40[0x98];                  // 0x40

    Member_140F69A60(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F69A60
};

struct Member_140F699F0 : MemberInfo
{
    char aUnk40[0x98];                  // 0x40

    Member_140F699F0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F699F0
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

extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x7, false, pClass, szName, pValue, pTraits)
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

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
bool sub_00000001407E9260();   // 0x00000001407E9260
void sub_0000000140519EB4();   // 0x0000000140519EB4
void sub_0000000140519EE8();   // 0x0000000140519EE8
void sub_0000000140519EBC();   // 0x0000000140519EBC
void sub_0000000140F69F18();   // 0x0000000140F69F18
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
    explicit Settings(struct Handler18* pfnCall) : nFlags(0)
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
        tHandler18.Set(sub_00000001403264A0(0), (void*)pfnCall);
    }

    explicit Settings(int n) : nFlags(0)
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
        n50 = n;
        szCaption = 0;
        p60 = 0;
        nFlags = 8;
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
    // How much room to make for n elements.
    static unsigned int Grown(unsigned int n)
    {
        if (n == 0)
            return n + 8;
        return n + 8 + (n >> 1);
    }
    int PushBack(const Entry& tEntry)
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
            new (pSlot) Entry(tEntry);
        return nIndex;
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

    // These settings joined with others, as a new object.
    SwitchSettings With(const Settings& tOther) const
    {
        SwitchSettings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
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
    ((IntSettings*)((char*)this + 0x40))->Join(tOther);
    return this;
}

// A counted reference, a list of them and the named values of a member that holds such a list.
struct Reference
{
    void* p;
    ~Reference();   // 0x00000001407EA300
};
struct ReferenceList
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
    ~ReferenceList();   // 0x00000001407E9A20
};
struct ReferenceEntries
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
    ~ReferenceEntries();   // 0x00000001407EA5F0
};

// The settings of a member that holds a list of references.
struct PinSettings : Settings
{
    Reference aLimits[2];               // 0x68
    ReferenceList tStart;               // 0x78
    ReferenceEntries tEntries;          // 0x88

    PinSettings();   // 0x0000000140F69940
    explicit PinSettings(struct Handler18* pfnCall) : PinSettings()
    {
        tHandler18.Set(sub_00000001403264A0(0), (void*)pfnCall);
    }
};
struct Settings_140F69D70;
void sub_0000000140F69D70(Settings_140F69D70* pThis, Settings_140F69D70* pOther);   // 0x0000000140F69D70
inline MemberInfo* MemberInfo::Apply(const PinSettings& tSettings)
{
    sub_0000000140F69D70((Settings_140F69D70*)((char*)this + 0x40), (Settings_140F69D70*)&tSettings);
    return this;
}

// Registers the class with its reflected members.
// 0x0000000140F674D0
ClassInfo* sub_0000000140F674D0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNode";
    pClass->nSize = 0x130;
    AddFirst<Member_140F5D060>(pClass, "CustomName", pObject + 0x50)
        ->Apply(Settings(25).With(Settings("Name of the node")))
        ->Add<Member_140F5D060>("Description", pObject + 0xA0)
        ->Apply(Settings(26).With(Settings("Description of the node")))
        ->Add<Member_140F079B0>("Active", pObject + 0xF0)
        ->Apply(SwitchSettings(true).With(Settings((void*)sub_00000001407E9260)).With(Settings("Determines if the node is enabled or disabled (acts as a pass-through when disabled)")))
        ->Add<IntMember>("ExecStage", pObject + 0xF4)
        ->ApplyHere(IntSettings(2, 0).With(IntSettings("Auto", 0)).With(IntSettings("Spawn", 1)).With(IntSettings("Evolve", 2)).With(Settings((Handler38*)sub_0000000140519EB4)).With(Settings((void*)sub_00000001407E9260)).With(Settings("Desired evolve behavior of the node")))
        ->Add<IntMember>("ExecFrequency", pObject + 0xF8)
        ->ApplyHere(IntSettings(2, 0).With(IntSettings("Auto", 0)).With(IntSettings("Low", 1)).With(IntSettings("Medium", 2)).With(IntSettings("High", 3)).With(IntSettings("Full", 4)).With(Settings((Handler38*)sub_0000000140519EE8)).With(Settings((void*)sub_00000001407E9260)).With(Settings("Desired update rate of the node. Determines how frequently the node update will tick, based on the current LOD.")))
        ->Category("Internal")
        ->Add<Member_140F69A60>("InputPins", pObject + 0x100)
        ->Apply(PinSettings((Handler18*)sub_0000000140519EBC))
        ->Add<Member_140F699F0>("OutputPins", pObject + 0x110)
        ->Apply(PinSettings((Handler18*)sub_0000000140F69F18))
        ->sub_0000000140F5C530("WorkspacePosition", pObject + 0x120)
        ->Add<Member1>("WorkspaceRollupState", pObject + 0x128);
    pClass->Finish(pObject);
    return pClass;
}
