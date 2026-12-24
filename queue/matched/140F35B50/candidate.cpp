// iblis: std:c++17
#include <intrin.h>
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
    // Joins the settings of a number member with this one's.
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

    // Joins the settings of a text member with this one's.
    MemberInfo* Apply(const struct TextSettings& tSettings);
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct Member_140EF4790 : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    Member_140EF4790(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140EF4790
};

struct StringMember : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407793C0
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
    Slot();   // 0x0000000140772850
};

// A member's settings when its value is four numbers.
// The value of a list's element, four numbers, left as it is at first.
struct FourNumbers
{
    int a[4];                           // 0x00
    FourNumbers();   // 0x00000001402DCFB0
    // iblis: differs an empty constructor, folded with the functions that return their argument
};
// The same for four switches.
struct FourSwitches
{
    bool a[4];                          // 0x00
    FourSwitches();   // 0x00000001402DCFB0
    // iblis: differs an empty constructor, folded with the functions that return their argument
};

// A list member's settings: its limits, the elements it starts with and named values.
struct TraitsA8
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
    FourNumbers aLimits[2];             // 0x68
    Storage tStart;                     // 0x88
    Storage tStorage;                   // 0x98

    __forceinline TraitsA8() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};
// The same for a list of switches.
struct Traits90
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
    FourSwitches aLimits[2];            // 0x68
    Storage tStart;                     // 0x70
    Storage tStorage;                   // 0x80

    __forceinline Traits90() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};


extern const char g_00000001416C42E0[];   // 0x00000001416C42E0
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x12, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001416C42E0;
    }
};

struct Member1 : Member1Base
{
    TraitsA8 tTraits;                    // 0x40

    __forceinline Member1(ClassInfo* pClass, const char* szName, void* pValue)
        : Member1Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

extern const char g_00000001416C42E0_Second[];   // 0x00000001416C42E0
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member2Base : MemberInfo
{
    __forceinline Member2Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0xA, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001416C42E0_Second;
    }
};

struct Member2 : Member2Base
{
    TraitsA8 tTraits;                    // 0x40

    __forceinline Member2(ClassInfo* pClass, const char* szName, void* pValue)
        : Member2Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

extern const char g_0000000141668D38[];   // 0x0000000141668D38
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member3Base : MemberInfo
{
    __forceinline Member3Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo((int)0x80000006, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141668D38;
    }
};

struct Member3 : Member3Base
{
    Traits90 tTraits;                    // 0x40

    __forceinline Member3(ClassInfo* pClass, const char* szName, void* pValue)
        : Member3Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
bool sub_0000000140778140();   // 0x0000000140778140
bool sub_00000001400979B0();   // 0x00000001400979B0
struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Handler() {}
    Handler(const Handler& tOther) : pObject(0), pfnCall(0) { pfnCall = tOther.pfnCall; pObject = tOther.pObject; }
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
        tHandler08.Set(sub_00000001402DCFB0(0), pfnCall);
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

    __forceinline Settings(const Settings& tOther)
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
            if (!sub_00000001407A5400((Array_1407A5400*)this, nNew))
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
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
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
    IntSettings(const IntSettings& tOther);   // 0x0000000140E832A0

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
    Text& operator=(Text&& tOther)
    {
        TextData* pMine = pData;
        pData = tOther.pData;
        tOther.pData = pMine;
        tOther.Assign(0);
        return *this;
    }
    __forceinline ~Text()
    {
        TextData* pOld = pData;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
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

// Registers the class with its reflected members.
// 0x0000000140F35B50
ClassInfo* sub_0000000140F35B50(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodeSamplerData_EventStream_Payload";
    pClass->nSize = 0x98;
    AddFirst<Member_140EF4790>(pClass, "Description", pObject + 0x50)
        ->Apply(Settings(26).With(Settings("Description of the payload")))
        ->Add<StringMember>("SelfName", pObject + 0x58)
        ->Apply(TextSettings(Text()) << Settings((void*)sub_0000000140778140) << Settings("Determines if the payload is enabled or disabled (falls-through its data)"))
        ->sub_0000000140778BF0("Type", pObject + 0x60)
        ->Apply(IntSettings(2, 9).With(IntSettings(g_0000000141579168, 9)).With(IntSettings(g_0000000141579180, 10)).With(IntSettings(g_0000000141579198, 11)).With(IntSettings(g_00000001415791B0, 12)).With(IntSettings(g_0000000141579108, 5)).With(IntSettings(g_0000000141579120, 6)).With(IntSettings(g_0000000141579138, 7)).With(IntSettings(g_0000000141579150, 8)).With(IntSettings(g_00000001415790A8, 1)).With(IntSettings(g_00000001415790C0, 2)).With(IntSettings(g_00000001415790D8, 3)).With(IntSettings(g_00000001415790F0, 4)).With(IntSettings(g_00000001415791C8, 13)).With(Settings((void*)sub_0000000140778140)))
        ->Category("Internal")
        ->Add<Member1>("ValuesF4", pObject + 0x68)
        ->Apply(Settings((void*)sub_00000001400979B0))
        ->Add<Member2>("ValuesI4", pObject + 0x78)
        ->Apply(Settings((void*)sub_00000001400979B0))
        ->Add<Member3>("ValuesB4", pObject + 0x88)
        ->Apply(Settings((void*)sub_00000001400979B0));
    pClass->Finish(pObject);
    return pClass;
}
