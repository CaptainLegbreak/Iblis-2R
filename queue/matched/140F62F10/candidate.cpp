// iblis: std:c++17
#include <intrin.h>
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

extern const char* g_000000014165AE30;   // 0x000000014165AE30
// iblis: differs only the name is read here, the first field of the entry that starts at this address
extern const char* g_000000014165AE48;   // 0x000000014165AE48
extern const char* g_000000014165AE60;   // 0x000000014165AE60
extern const char* g_000000014165AE78;   // 0x000000014165AE78
extern const char* g_000000014165AE90;   // 0x000000014165AE90
extern const char* g_000000014165AEA8;   // 0x000000014165AEA8
extern const char* g_000000014165AEC0;   // 0x000000014165AEC0
extern const char* g_000000014165AED8;   // 0x000000014165AED8
extern const char* g_000000014165AEF0;   // 0x000000014165AEF0
extern const char* g_000000014165AF08;   // 0x000000014165AF08
extern const char* g_000000014165AF20;   // 0x000000014165AF20
extern const char* g_000000014165AF38;   // 0x000000014165AF38
extern const char* g_000000014165AF50;   // 0x000000014165AF50
extern const char* g_000000014165AF68;   // 0x000000014165AF68
extern const char* g_000000014165AF80;   // 0x000000014165AF80
extern const char* g_000000014165AF98;   // 0x000000014165AF98
extern const char* g_000000014165AFB0;   // 0x000000014165AFB0
extern const char* g_000000014165AFC8;   // 0x000000014165AFC8
extern const char* g_000000014165AFE0;   // 0x000000014165AFE0
extern const char* g_000000014165AFF8;   // 0x000000014165AFF8
extern const char* g_000000014165B010;   // 0x000000014165B010
extern const char* g_000000014165B028;   // 0x000000014165B028
extern const char* g_000000014165B040;   // 0x000000014165B040
extern const char* g_000000014165B058;   // 0x000000014165B058
extern const char* g_000000014165B070;   // 0x000000014165B070
extern const char* g_000000014165B088;   // 0x000000014165B088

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
    Guid() {}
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
// A name as a member keeps it.
struct Name
{
    const char* sz;
    Name() {}
    Name(const char* s) : sz(s) {}
    Name& operator=(const Name& t) { sz = t.sz; return *this; }
};
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    int nKind;                          // 0x08
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    Guid tIndex;                        // 0x28
    Name szName;                 // 0x30
    const char* szCategory;             // 0x38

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
        nKind = nKindIn;
        if (bList)
            nKind |= 0x80000000;
    }

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);
        return this;
    }

    MemberInfo* sub_00000001407E9D10(const char* szName, void* pValue);   // 0x00000001407E9D10
    // Joins the settings of an on/off member with this one's.
    MemberInfo* Apply(const struct SwitchSettings& tSettings)
    {
        sub_0000000140F07D70((struct Settings_140F07D70*)((char*)this + 0x40), (struct Settings_140F07D70*)&tSettings);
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

    // The same as Apply, out of line.
    MemberInfo* sub_0000000140F07240(const struct IntSettings& tSettings);   // 0x0000000140F07240
    MemberInfo* Apply(const struct TextSettings& tSettings);
    // The same for a member of 4 numbers, out of line.
    MemberInfo* sub_0000000140F7FF20(const struct Vec4Settings& tSettings);   // 0x0000000140F7FF20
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

struct StringMember : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA4E0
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

struct Slot
{
    long long nValue;                   // 0x00
    Slot();   // 0x00000001407E3970
};

// A member's settings when it keeps two strings.
struct Traits80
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
    void* p78;                          // 0x78
    Storage tStorage;                   // 0x80

    __forceinline Traits80() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage), p78(0) {}
};

extern const char g_00000001417AFC40[];   // 0x00000001417AFC40
extern long long g_0000000141E0EDB0;   // 0x0000000141E0EDB0
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40;
    }
};

struct Member1 : Member1Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member1(ClassInfo* pClass, const char* szName, void* pValue)
        : Member1Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EDB0;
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
struct CParticleNodePinAbstract : Base_1, Base_2
{
    bool sub_0000000140519EB4();   // 0x0000000140519EB4
    bool sub_00000001407E9260();   // 0x00000001407E9260
    // Another function with the same code, which the original link put at the same address.
    bool sub_00000001407E9260_2();   // 0x00000001407E9260
};
typedef bool (CParticleNodePinAbstract::*MemberCall)();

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
    Handler(char* pOwner, MemberCall pfn) { tClosure.Bind(pOwner, pfn); }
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
        tHandler38 = MakeHandler(0, pfn);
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
        tHandler08 = MakeHandler(0, pfn);
    }
};

struct Array_140816520;
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520
struct Index_140F69CE0
{
    int nValue;
};

enum Push { PUSH };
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
    Index_140F69CE0 Add(const Entry& tEntry);   // 0x0000000140F69CE0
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
    __forceinline IntSettings(Late, const char* szName, const int& nValue) : Settings(&tEntries)
    {
        tEntries.PushBack(Entry(szName, nValue));
    }
    __forceinline IntSettings(Push, const char* szName, int nValue) : Settings(&tEntries) { tEntries.Add(Entry(szName, nValue)); }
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
};

// A text's characters, shared between the strings that hold it.
struct TextData
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                // 0x08
};
struct SharedRef_0000000140614050;
struct Shared_0000000140614050;
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
struct TextRef
{
    TextData* pData;
    void Assign(TextData* pOther) { sub_000000014061D0E0((SharedRef_0000000140614050*)this, (Shared_0000000140614050*)pOther); }
};
struct Text : TextRef
{

    Text() { pData = 0; }
    Text(Text&& tOther) { pData = tOther.pData; tOther.pData = 0; }
};

struct Tail_140F69890;
Tail_140F69890* sub_0000000140F69890(Tail_140F69890* pThis, const Tail_140F69890* pOther);   // 0x0000000140F69890
// A counted text reference that is copied out of line, and one that is copied in place.
struct Ref_140614030
{
    TextData* pData;
    Ref_140614030* sub_0000000140614030(const Ref_140614030* pOther);   // 0x0000000140614030
    Ref_140614030(const Ref_140614030& tOther) { sub_0000000140614030(&tOther); }
};
struct TextStart : TextRef
{
    TextStart(const TextStart& tOther)
    {
        pData = tOther.pData;
        if (pData)
            _InterlockedIncrement(&pData->nRefs);
    }
};
struct TextEntries
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
    TextEntries(const TextEntries& tOther) { sub_0000000140F69890((Tail_140F69890*)this, (const Tail_140F69890*)&tOther); }
};

// The settings of a text member: its limits, the text it starts with and named values.
struct TextSettings : Settings
{
    Ref_140614030 aLimits[2];           // 0x68: the smallest and the largest
    TextStart tStart;                   // 0x78: the text it starts with
    TextEntries tEntries;               // 0x80

    __forceinline TextSettings(const TextSettings& tOther) = default;
    TextSettings();   // 0x00000001407EA790
    explicit TextSettings(const Text& tStartIn) : TextSettings()
    {
        tStart.Assign(tStartIn.pData);
        nFlags = 4;
    }
    ~TextSettings();   // 0x00000001407E9E90
};
// The settings of a text member joined with others, as a new object.
// 0x0000000140F696D0
static __declspec(noinline) TextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond)
{
    TextSettings tResult(tFirst);
    sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tSecond);
    return tResult;
}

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

    Vec2() {}
    explicit Vec2(int n) { x = n; y = n; }
};
struct Settings_140F97A70;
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

// The settings that hold the handler at +0x08.
__forceinline Settings LateHandler08(const MemberMethod& tMethod) { return Settings(HANDLER08, tMethod.pfn); }

// 4 numbers with a fraction.
struct FloatVec4
{
    float x, y, z, w;

    explicit FloatVec4(float f) { x = f; y = f; z = f; w = f; }
    FloatVec4(float x_, float y_, float z_, float w_) { x = x_; y = y_; z = z_; w = w_; }
};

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

// The same out of line: further down the function the compiler no longer put them in place.
Settings sub_0000000140F5C290(MemberCall pfn);   // 0x0000000140F5C290
// iblis: differs the recorded body names the two halves of the member function pointer; here it gets the pointer itself, and the settings are returned by value

// 0x0000000140F6BC30
static __declspec(noinline) Settings sub_0000000140F6BC30(const char* szCaption)
{
    return Settings(szCaption);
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
// 0x0000000140F62F10
ClassInfo* sub_0000000140F62F10(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodePinAbstract";
    pClass->nSize = 0x70;
    AddFirst<StringMember>(pClass, "SelfName", pObject + 0x50)
        ->Apply(TextSettings(Text()) << LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_00000001407E9260)) << LateCaption("Pin name"))
        ->sub_00000001407E9D10("Type", pObject + 0x58)
        ->Apply(IntSettings(2, 0) << IntSettings(g_000000014165AE30, 0) << IntSettings(g_000000014165AF08, 9) << IntSettings(g_000000014165AF20, 10) << IntSettings(g_000000014165AF38, 11) << IntSettings(g_000000014165AF50, 12) << IntSettings(g_000000014165AEA8, 5) << IntSettings(g_000000014165AEC0, 6) << IntSettings(g_000000014165AED8, 7) << IntSettings(g_000000014165AEF0, 8) << IntSettings(g_000000014165AE48, 1) << IntSettings(g_000000014165AE60, 2) << IntSettings(g_000000014165AE78, 3) << IntSettings(g_000000014165AE90, 4) << IntSettings(g_000000014165AF68, 13) << IntSettings(g_000000014165AF80, 14) << IntSettings(g_000000014165AF98, 15) << IntSettings(g_000000014165AFB0, 16) << IntSettings(g_000000014165AFC8, 17) << IntSettings(g_000000014165AFE0, 18) << IntSettings(g_000000014165AFF8, 19) << IntSettings(g_000000014165B010, 20) << IntSettings(g_000000014165B028, 21) << IntSettings(g_000000014165B040, 22) << IntSettings(g_000000014165B058, 23) << IntSettings(g_000000014165B070, 24) << IntSettings(g_000000014165B088, 25) << LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_0000000140519EB4)) << LateCaption("Pin type"))
        ->Add<Member_140F079B0>("Visible", pObject + 0x5C)
        ->Apply(SwitchSettings(true) << LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_00000001407E9260_2)) << LateCaption("Pin visibility"))
        ->Add<Member_140F079B0>("ExportInParent", pObject + 0x5D)
        ->Apply(LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_00000001407E9260)))
        ->Category("Internal")
        ->Add<Member1>("Owner", pObject + 0x60)
        ->sub_00000001407E9D10("BaseType", pObject + 0x68)
        ->sub_0000000140F07240((IntSettings(2, 0) << IntSettings(g_000000014165AE30, 0) << IntSettings(g_000000014165AF08, 9) << IntSettings(g_000000014165AF20, 10) << IntSettings(g_000000014165AF38, 11) << IntSettings(g_000000014165AF50, 12) << IntSettings(g_000000014165AEA8, 5) << IntSettings(g_000000014165AEC0, 6) << IntSettings(g_000000014165AED8, 7) >> IntSettings(PUSH, g_000000014165AEF0, 8) >> sub_0000000140F69800(g_000000014165AE48, 1) >> sub_0000000140F69800(g_000000014165AE60, 2) >> sub_0000000140F69800(g_000000014165AE78, 3) >> sub_0000000140F69800(g_000000014165AE90, 4) >> sub_0000000140F69800(g_000000014165AF68, 13) >> sub_0000000140F69800(g_000000014165AF80, 14) >> sub_0000000140F69800(g_000000014165AF98, 15) >> sub_0000000140F69800(g_000000014165AFB0, 16) >> sub_0000000140F69800(g_000000014165AFC8, 17) >> sub_0000000140F69800(g_000000014165AFE0, 18) >> sub_0000000140F69800(g_000000014165AFF8, 19) >> sub_0000000140F69800(g_000000014165B010, 20) >> sub_0000000140F69800(g_000000014165B028, 21) >> sub_0000000140F69800(g_000000014165B040, 22) >> sub_0000000140F69800(g_000000014165B058, 23) >> sub_0000000140F69800(g_000000014165B070, 24) >> sub_0000000140F69800(g_000000014165B088, 25)) ->* sub_0000000140F5C290(&CParticleNodePinAbstract::sub_0000000140519EB4) ->* sub_0000000140F6BC30("Pin base type"));
    pClass->Finish(pObject);
    return pClass;
}
