// iblis: std:c++17
#include <intrin.h>
typedef void* (*Alloc_141CF8060)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141CF8060 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

typedef void (*Free_141CF8068)(void* pMemory, int nFlags);
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlignment, nFlags) : sub_0000000140771E50(nSize, nAlignment, nFlags);
}

inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

extern const char* g_0000000141579090;   // 0x0000000141579090
// iblis: differs only the name is read here, the first field of the entry that starts at this address
extern const char* g_00000001415790A8;   // 0x00000001415790A8
extern const char* g_00000001415790C0;   // 0x00000001415790C0
extern const char* g_00000001415790D8;   // 0x00000001415790D8
extern const char* g_00000001415790F0;   // 0x00000001415790F0
extern const char* g_0000000141579108;   // 0x0000000141579108
extern const char* g_0000000141579120;   // 0x0000000141579120
extern const char* g_0000000141579138;   // 0x0000000141579138
extern const char* g_0000000141579150;   // 0x0000000141579150
extern const char* g_0000000141579168;   // 0x0000000141579168
extern const char* g_0000000141579180;   // 0x0000000141579180
extern const char* g_0000000141579198;   // 0x0000000141579198
extern const char* g_00000001415791B0;   // 0x00000001415791B0
extern const char* g_00000001415791C8;   // 0x00000001415791C8
extern const char* g_00000001415791E0;   // 0x00000001415791E0
extern const char* g_00000001415791F8;   // 0x00000001415791F8
extern const char* g_0000000141579210;   // 0x0000000141579210
extern const char* g_0000000141579228;   // 0x0000000141579228
extern const char* g_0000000141579240;   // 0x0000000141579240
extern const char* g_0000000141579258;   // 0x0000000141579258
extern const char* g_0000000141579270;   // 0x0000000141579270
extern const char* g_0000000141579288;   // 0x0000000141579288
extern const char* g_00000001415792A0;   // 0x00000001415792A0
extern const char* g_00000001415792B8;   // 0x00000001415792B8
extern const char* g_00000001415792D0;   // 0x00000001415792D0
extern const char* g_00000001415792E8;   // 0x00000001415792E8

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

// Not original: gives a value its own stack place, as in the original, by keeping its address in a local for a moment.
// No code comes from it, and the form the original used is unknown. Used in 3 places here: the smallest value of a number, of
// two numbers and of four (the first value of two numbers goes through the same line).
#define KEEP_PLACE(tValue)      \
    const void* apPlace[1];     \
    apPlace[0] = &tValue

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

struct Settings_140E83A40;
void sub_0000000140E83A40(Settings_140E83A40* pThis, Settings_140E83A40* pOther);   // 0x0000000140E83A40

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
};

struct Settings_140E837C0;
void sub_0000000140E837C0(Settings_140E837C0* pThis, Settings_140E837C0* pOther);   // 0x0000000140E837C0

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
        nKind = nKindIn;
        if (bList)
            nKind |= 0x80000000;
    }

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_000000014077DC50((Settings_14077DC50*)((char*)this + 0x40), (const Settings_14077DC50*)&tSettings);
        return this;
    }

    MemberInfo* sub_0000000140778BF0(const char* szName, void* pValue);   // 0x0000000140778BF0
    // Joins the settings of an on/off member with this one's.
    MemberInfo* Apply(const struct SwitchSettings& tSettings)
    {
        sub_0000000140E83A40((struct Settings_140E83A40*)((char*)this + 0x40), (struct Settings_140E83A40*)&tSettings);
        return this;
    }

    MemberInfo* Apply(const struct IntSettings& tSettings)
    {
        sub_0000000140E837C0((struct Settings_140E837C0*)((char*)this + 0x40), (struct Settings_140E837C0*)&tSettings);
        return this;
    }

    // Names the category that the class's next members are listed under.
    MemberInfo* Category(const char* szNameIn)
    {
        pClass->szCategory = szNameIn;
        return this;
    }

    // The same as Apply, out of line.
    MemberInfo* sub_0000000140E82F10(const struct IntSettings& tSettings);   // 0x0000000140E82F10
    MemberInfo* Apply(const struct TextSettings& tSettings);
    // The same for a member of 4 numbers, out of line.
    MemberInfo* sub_0000000140EFBBF0(const struct Vec4Settings& tSettings);   // 0x0000000140EFBBF0
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct Member_140E83680 : MemberInfo
{
    char aUnk40[0x80];                  // 0x40

    Member_140E83680(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140E83680
};

struct StringMember : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407793C0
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
    Slot();   // 0x0000000140772850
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

extern const char g_00000001416C2640[];   // 0x00000001416C2640
extern long long g_0000000141D1FB80;   // 0x0000000141D1FB80
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001416C2640;
    }
};

struct Member1 : Member1Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member1(ClassInfo* pClass, const char* szName, void* pValue)
        : Member1Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141D1FB80;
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

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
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
    bool sub_00000001404ABB24();   // 0x00000001404ABB24
    bool sub_0000000140778140();   // 0x0000000140778140
    // Another function with the same code, which the original link put at the same address.
    bool sub_0000000140778140_2();   // 0x0000000140778140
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
    return sub_00000001402DCFB0(pOwner + u.s.nAdjust);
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

struct Array_1407A5400;
bool sub_00000001407A5400(Array_1407A5400* pArray, unsigned int nCount);   // 0x00000001407A5400
struct Index_140EE59B0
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
    Index_140EE59B0 Add(const Entry& tEntry);   // 0x0000000140EE59B0
    __forceinline int PushBack(const Entry& tEntry)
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
    SwitchSettings(const SwitchSettings& tOther);   // 0x0000000140E83520
    ~SwitchSettings();   // 0x0000000140E7E5B0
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
    IntSettings(const IntSettings& tOther);   // 0x0000000140E832A0
    ~IntSettings();   // 0x0000000140779190

    // Joins other settings of the same kind with these.
    __forceinline void Join(const IntSettings& tOther)
    {
        unsigned int nCount = tOther.tEntries.nSize;
        if (nCount)
        {
            EntryArray& tMine = tEntries;
            unsigned int nTotal = tMine.nSize + nCount;
            if (nTotal > tMine.nCapacity)
                sub_00000001407A5400((Array_1407A5400*)&tMine, nTotal);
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
        sub_000000014077DC50((Settings_14077DC50*)this, (const Settings_14077DC50*)&tOther);
    }
};

// 4 numbers of one value.
struct Vec4
{
    int x, y, z, w;
};
struct Settings_140EFC080;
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
struct SharedRef_00000001405A5060;
struct Shared_00000001405A5060;
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
struct TextRef
{
    TextData* pData;
    void Assign(TextData* pOther) { sub_00000001405AD780((SharedRef_00000001405A5060*)this, (Shared_00000001405A5060*)pOther); }
};
struct Text : TextRef
{

    Text() { pData = 0; }
    Text(Text&& tOther) { pData = tOther.pData; tOther.pData = 0; }
};

struct Tail_140EE5560;
Tail_140EE5560* sub_0000000140EE5560(Tail_140EE5560* pThis, const Tail_140EE5560* pOther);   // 0x0000000140EE5560
// A counted text reference that is copied out of line, and one that is copied in place.
struct Ref_1405A5040
{
    TextData* pData;
    Ref_1405A5040* sub_00000001405A5040(const Ref_1405A5040* pOther);   // 0x00000001405A5040
    Ref_1405A5040(const Ref_1405A5040& tOther) { sub_00000001405A5040(&tOther); }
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
    TextEntries(const TextEntries& tOther) { sub_0000000140EE5560((Tail_140EE5560*)this, (const Tail_140EE5560*)&tOther); }
};

// The settings of a text member: its limits, the text it starts with and named values.
struct TextSettings : Settings
{
    Ref_1405A5040 aLimits[2];           // 0x68: the smallest and the largest
    TextStart tStart;                   // 0x78: the text it starts with
    TextEntries tEntries;               // 0x80

    __forceinline TextSettings(const TextSettings& tOther) = default;
    TextSettings();   // 0x0000000140779670
    explicit TextSettings(const Text& tStartIn) : TextSettings()
    {
        tStart.Assign(tStartIn.pData);
        nFlags = 4;
    }
    ~TextSettings();   // 0x0000000140778D70
};
// The settings of a text member joined with others, as a new object.
// 0x0000000140EE53A0
static __declspec(noinline) TextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond)
{
    TextSettings tResult(tFirst);
    sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tSecond);
    return tResult;
}

struct Settings_140EE5870;
void sub_0000000140EE5870(Settings_140EE5870* pThis, Settings_140EE5870* pOther);   // 0x0000000140EE5870
inline MemberInfo* MemberInfo::Apply(const TextSettings& tSettings)
{
    sub_0000000140EE5870((Settings_140EE5870*)((char*)this + 0x40), (Settings_140EE5870*)&tSettings);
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
    sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tSecond);
    return tResult;
}

// Two numbers of one value.
struct Vec2
{
    int x, y;

    Vec2() {}
    explicit Vec2(int n) { x = n; y = n; }
};
struct Settings_140F13740;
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

    Vec2Fields();   // 0x0000000140ED9020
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
    sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tSecond);
    return tResult;
}

__forceinline IntSettings operator<<(const IntSettings& tFirst, const IntSettings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_0000000140E837C0((Settings_140E837C0*)&tResult, (Settings_140E837C0*)&tSecond);
    return tResult;
}

// The same out of line: further down the function the compiler no longer put them in place.
Settings sub_0000000140ED7F60(MemberCall pfn);   // 0x0000000140ED7F60
// iblis: differs the recorded body names the two halves of the member function pointer; here it gets the pointer itself, and the settings are returned by value

// 0x0000000140EE7900
static __declspec(noinline) Settings sub_0000000140EE7900(const char* szCaption)
{
    return Settings(szCaption);
}

// 0x0000000140EE54D0
static __declspec(noinline) IntSettings sub_0000000140EE54D0(const char* szName, const int& nValue)
{
    return IntSettings(LATE, szName, nValue);
}

// 0x0000000140E82F80
static __declspec(noinline) IntSettings operator>>(const IntSettings& tFirst, const IntSettings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_0000000140E837C0((Settings_140E837C0*)&tResult, (Settings_140E837C0*)&tSecond);
    return tResult;
}

// 0x0000000140E82EE0
static __declspec(noinline) IntSettings operator->*(const IntSettings& tFirst, const Settings& tSecond)
{
    IntSettings tResult(tFirst);
    sub_000000014077DC50((Settings_14077DC50*)&tResult, (const Settings_14077DC50*)&tSecond);
    return tResult;
}

// Registers the class with its reflected members.
// 0x0000000140EDEBE0
ClassInfo* sub_0000000140EDEBE0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodePinAbstract";
    pClass->nSize = 0x70;
    AddFirst<StringMember>(pClass, "SelfName", pObject + 0x50)
        ->Apply(TextSettings(Text()) << LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_0000000140778140)) << LateCaption("Pin name"))
        ->sub_0000000140778BF0("Type", pObject + 0x58)
        ->Apply(IntSettings(2, 0) << IntSettings(g_0000000141579090, 0) << IntSettings(g_0000000141579168, 9) << IntSettings(g_0000000141579180, 10) << IntSettings(g_0000000141579198, 11) << IntSettings(g_00000001415791B0, 12) << IntSettings(g_0000000141579108, 5) << IntSettings(g_0000000141579120, 6) << IntSettings(g_0000000141579138, 7) << IntSettings(g_0000000141579150, 8) << IntSettings(g_00000001415790A8, 1) << IntSettings(g_00000001415790C0, 2) << IntSettings(g_00000001415790D8, 3) << IntSettings(g_00000001415790F0, 4) << IntSettings(g_00000001415791C8, 13) << IntSettings(g_00000001415791E0, 14) << IntSettings(g_00000001415791F8, 15) << IntSettings(g_0000000141579210, 16) << IntSettings(g_0000000141579228, 17) << IntSettings(g_0000000141579240, 18) << IntSettings(g_0000000141579258, 19) << IntSettings(g_0000000141579270, 20) << IntSettings(g_0000000141579288, 21) << IntSettings(g_00000001415792A0, 22) << IntSettings(g_00000001415792B8, 23) << IntSettings(g_00000001415792D0, 24) << IntSettings(g_00000001415792E8, 25) << LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_00000001404ABB24)) << LateCaption("Pin type"))
        ->Add<Member_140E83680>("Visible", pObject + 0x5C)
        ->Apply(SwitchSettings(true) << LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_0000000140778140_2)) << LateCaption("Pin visibility"))
        ->Add<Member_140E83680>("ExportInParent", pObject + 0x5D)
        ->Apply(LateHandler08(MemberMethod(&CParticleNodePinAbstract::sub_0000000140778140)))
        ->Category("Internal")
        ->Add<Member1>("Owner", pObject + 0x60)
        ->sub_0000000140778BF0("BaseType", pObject + 0x68)
        ->sub_0000000140E82F10((IntSettings(2, 0) << IntSettings(g_0000000141579090, 0) << IntSettings(g_0000000141579168, 9) << IntSettings(g_0000000141579180, 10) << IntSettings(g_0000000141579198, 11) << IntSettings(g_00000001415791B0, 12) << IntSettings(g_0000000141579108, 5) << IntSettings(g_0000000141579120, 6) << IntSettings(g_0000000141579138, 7) >> IntSettings(PUSH, g_0000000141579150, 8) >> sub_0000000140EE54D0(g_00000001415790A8, 1) >> sub_0000000140EE54D0(g_00000001415790C0, 2) >> sub_0000000140EE54D0(g_00000001415790D8, 3) >> sub_0000000140EE54D0(g_00000001415790F0, 4) >> sub_0000000140EE54D0(g_00000001415791C8, 13) >> sub_0000000140EE54D0(g_00000001415791E0, 14) >> sub_0000000140EE54D0(g_00000001415791F8, 15) >> sub_0000000140EE54D0(g_0000000141579210, 16) >> sub_0000000140EE54D0(g_0000000141579228, 17) >> sub_0000000140EE54D0(g_0000000141579240, 18) >> sub_0000000140EE54D0(g_0000000141579258, 19) >> sub_0000000140EE54D0(g_0000000141579270, 20) >> sub_0000000140EE54D0(g_0000000141579288, 21) >> sub_0000000140EE54D0(g_00000001415792A0, 22) >> sub_0000000140EE54D0(g_00000001415792B8, 23) >> sub_0000000140EE54D0(g_00000001415792D0, 24) >> sub_0000000140EE54D0(g_00000001415792E8, 25)) ->* sub_0000000140ED7F60(&CParticleNodePinAbstract::sub_00000001404ABB24) ->* sub_0000000140EE7900("Pin base type"));
    pClass->Finish(pObject);
    return pClass;
}
