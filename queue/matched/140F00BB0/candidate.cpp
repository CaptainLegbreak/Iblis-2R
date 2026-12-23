// iblis: std:c++17
#include <emmintrin.h>
typedef void* (*Alloc_141DE7268)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141DE7268 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

typedef void (*Free_141DE7278)(void* pMemory, int nFlags);
extern Free_141DE7278 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

// The free hook when one is installed, the default release otherwise.
// 0x00000001407E3010
inline void FreeMemory(void* pMemory, int nFlags = 0)
{
    if (!pMemory)
        return;
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}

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

// A member's kind; the top bit marks a list.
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

    void SetKind(int nKindIn, bool bList)
    {
        nKind = nKindIn;
        if (bList)
            nKind |= 0x80000000;
    }

    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_00000001417320E0), nKind(nKindIn), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
    }

    // The same for a list member that follows the first one.
    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn, bool bList)
        : pVtbl(g_00000001417320E0), nKind(bList ? nKindIn | 0x80000000 : nKindIn), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1), szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0) {}

    // The same for a member whose settings come right after it.
    __forceinline MemberInfo(ClassInfo* pClassIn, const char* szNameIn, int nKindIn, bool bList, void* pValueIn)
    {
        pVtbl = g_00000001417320E0;
        pValue = pValueIn;
        if (bList)
            nKind = nKindIn | 0x80000000;
        else
            nKind = nKindIn;
        szName = szNameIn;
        pTraits = this + 1;
        pClass = pClassIn;
        tIndex.nValue = -1;
        szCategory = pClassIn ? pClassIn->szCategory : 0;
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

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);
        return this;
    }

    MemberInfo* sub_0000000140F06F30(const char* szName, void* pValue);   // 0x0000000140F06F30
    // Joins the settings of an on/off member with this one's.
    MemberInfo* Apply(const struct SwitchSettings& tSettings)
    {
        sub_0000000140F07D70((struct Settings_140F07D70*)((char*)this + 0x40), (struct Settings_140F07D70*)&tSettings);
        return this;
    }

    // Joins the settings of a whole number member with this one's.
    MemberInfo* sub_0000000140F072E0(const struct IntSettingsData& tOther);   // 0x0000000140F072E0

    // Joins the settings of a number member with this one's.
    MemberInfo* Apply(const struct NumberSettings& tSettings)
    {
        sub_0000000140F07AF0((struct Settings_140F07AF0*)((char*)this + 0x40), (struct Settings_140F07AF0*)&tSettings);
        return this;
    }

    MemberInfo* Apply(const struct IntSettingsData& tSettings)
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

    // Joins the settings of a member of 3 numbers with this one's.
    MemberInfo* Apply(const struct Vec3Settings& tSettings);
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

struct TextData
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                // 0x08
};
struct StartText
{
    TextData* pData;                    // 0x00

    __forceinline StartText(TextData* pDataIn = 0) : pData(pDataIn)
    {
        if (pData)
            pData->nRefs++;
    }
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
    StartText tStart;                   // 0x78
    Storage tStorage;                   // 0x80

    __forceinline Traits80() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
};

// A member's settings when it holds a list.
struct Traits88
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
    Storage tList;                      // 0x78
    Storage tStorage;                   // 0x88

    __forceinline Traits88() : n00(0), p48(0), n50(0), p58(0), pStorage(&tStorage) {}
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

extern const char g_00000001417AFC40[];   // 0x00000001417AFC40
extern long long g_0000000141E0ED78;   // 0x0000000141E0ED78
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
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
        tTraits.p48 = &g_0000000141E0ED78;
    }
};

extern const char g_0000000141755E28[];   // 0x0000000141755E28
extern long long g_0000000141E0EE88;   // 0x0000000141E0EE88
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member2Base : MemberInfo
{
    __forceinline Member2Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits, true)
    {
        pVtbl = g_0000000141755E28;
    }
};

struct Member2 : Member2Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member2(ClassInfo* pClass, const char* szName, void* pValue)
        : Member2Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EE88;
    }
};

extern const char g_0000000141755E28_Second[];   // 0x0000000141755E28
extern long long g_0000000141E0ED78;   // 0x0000000141E0ED78
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member3Base : MemberInfo
{
    __forceinline Member3Base(ClassInfo* pClass, const char* szName, void* pValue)
        : MemberInfo(pClass, szName, 0x13, true, pValue)
    {
        pVtbl = g_0000000141755E28_Second;
    }
};

struct Member3 : Member3Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member3(ClassInfo* pClass, const char* szName, void* pValue)
        : Member3Base(pClass, szName, pValue)
    {
        tTraits.p48 = &g_0000000141E0ED78;
    }
};

extern const char g_00000001417AFC40_Second[];   // 0x00000001417AFC40
extern long long g_0000000141E0ED70;   // 0x0000000141E0ED70
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member4Base : MemberInfo
{
    __forceinline Member4Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Second;
    }
};

struct Member4 : Member4Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member4(ClassInfo* pClass, const char* szName, void* pValue)
        : Member4Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0ED70;
    }
};

extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member5Base : MemberInfo
{
    __forceinline Member5Base(ClassInfo* pClass, const char* szName, void* pValue)
        : MemberInfo(pClass, szName, 0x7, false, pValue)
    {
        pVtbl = g_0000000141755EA8;
    }
};

struct Member5 : Member5Base
{
    Traits78 tTraits;                    // 0x40

    __forceinline Member5(ClassInfo* pClass, const char* szName, void* pValue)
        : Member5Base(pClass, szName, pValue)
    {
        tTraits.p48 = 0;
    }
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
bool sub_00000001400A8580();   // 0x00000001400A8580
bool sub_0000000140F02D00(char*);   // 0x0000000140F02D00
bool sub_00000001407E9260();   // 0x00000001407E9260
int sub_0000000140F02D20(char*);   // 0x0000000140F02D20
int sub_0000000140F02D40(char*);   // 0x0000000140F02D40
int sub_0000000140F02D30(char*);   // 0x0000000140F02D30
struct Later {};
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

    // Filled in by the function that gets it.
    __forceinline explicit Settings(Later) {}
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
struct EntryStore
{
    Entry* pData;                       // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    explicit EntryStore(Later) {}
    EntryStore() : pData(0), nSize(0), nCapacity(0) {}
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
};

// The same, freed with its owner.
struct EntryArray : EntryStore
{
    EntryArray() {}
    explicit EntryArray(Later t) : EntryStore(t) {}
    ~EntryArray()
    {
        if (pData)
        {
            FreeMemory(pData);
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
struct NumberSettings : Settings
{
    float aLimits[3];                   // 0x68
    EntryArray tEntries;                // 0x78

    __forceinline NumberSettings() : Settings(Later()), tEntries(Later()) {}
    NumberSettings(int nWhich, float tValue) : Settings(&tEntries)
    {
        aLimits[nWhich] = tValue;
        nFlags = 1 << nWhich;
    }
    NumberSettings(const char* szName, int nValue) : Settings(&tEntries) { tEntries.PushBack(Entry(szName, nValue)); }
    NumberSettings(const NumberSettings& tOther);   // 0x0000000140F075D0
    // 0x00000001407EA2B0
    ~NumberSettings() {}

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
struct IntSettingsData : Settings
{
    int aLimits[3];                     // 0x68
    EntryStore tEntries;                // 0x78

    __forceinline IntSettingsData(int nWhich, int nValue) : Settings((EntryArray*)&tEntries)
    {
        aLimits[nWhich] = nValue;
        nFlags = 1 << nWhich;
    }
    __forceinline IntSettingsData(const char* szName, int nValue) : Settings((EntryArray*)&tEntries) { tEntries.PushBack(Entry(szName, nValue)); }
    IntSettingsData(const IntSettingsData& tOther);   // 0x0000000140F075D0

    // These settings joined with others, as a new object.
    template <class Result>
    __forceinline Result With(const Settings& tOther) const
    {
        Result tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
    template <class Result>
    __forceinline Result With(const IntSettingsData& tOther) const
    {
        Result tResult(*this);
        sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tOther);
        return tResult;
    }
};

// Settings freed in place.
struct IntSettings : IntSettingsData
{
    __forceinline IntSettings(int nWhich, int nValue) : IntSettingsData(nWhich, nValue) {}
    __forceinline IntSettings(const char* szName, int nValue) : IntSettingsData(szName, nValue) {}
    __forceinline IntSettings(const IntSettingsData& tOther) : IntSettingsData(tOther) {}
    __forceinline IntSettings(const IntSettings& tOther) : IntSettingsData(tOther) {}
    __forceinline ~IntSettings()
    {
        if (tEntries.pData)
        {
            FreeMemory(tEntries.pData);
            tEntries.pData = 0;
        }
    }
};

// Settings freed in place through the free function that is not inlined, as the sixth object below is.
void sub_00000001407E3010(void* pMemory, int nFlags);   // 0x00000001407E3010
struct HelperFreedSettings : IntSettingsData
{
    __forceinline HelperFreedSettings(const char* szName, int nValue) : IntSettingsData(szName, nValue) {}
    __forceinline ~HelperFreedSettings()
    {
        if (tEntries.pData)
        {
            sub_00000001407E3010(tEntries.pData, 0);
            tEntries.pData = 0;
        }
    }
};

// Settings freed through the destructor's own function, as the first five objects below are.
struct CalledSettings : IntSettingsData
{
    __forceinline CalledSettings(int nWhich, int nValue) : IntSettingsData(nWhich, nValue) {}
    __forceinline CalledSettings(const char* szName, int nValue) : IntSettingsData(szName, nValue) {}
    __forceinline CalledSettings(const IntSettingsData& tOther) : IntSettingsData(tOther) {}
    __forceinline CalledSettings(const CalledSettings& tOther) : IntSettingsData(tOther) {}
    ~CalledSettings();   // 0x00000001407EA2B0
};


// 3 numbers of one value.
struct Vec3
{
    float a[3];

    Vec3() {}
    explicit Vec3(float x) { a[0] = x; a[1] = x; a[2] = x; }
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
struct Range3
{
    Vec3 tMin;
    Vec3 tMax;
};

// The settings of a member of 3 numbers.
struct Vec3Settings : Settings
{
    Range3 tRange;                      // 0x68
    Vec3 tStart;                        // 0x80
    Entries3 tEntries;                  // 0x90

    __forceinline Vec3Settings(const Vec3Settings& tOther)
        : Settings(tOther), tRange(tOther.tRange), tStart(tOther.tStart), tEntries(tOther.tEntries)
    {
    }
    Vec3Settings();   // 0x0000000140F07F10
    explicit Vec3Settings(const Vec3& tStartIn) : Vec3Settings()
    {
        tStart = tStartIn;
        nFlags = 4;
    }
};

// The settings of a member joined with others, as a new object.
// 0x0000000140F07000
static __declspec(noinline) Vec3Settings operator<<(const Vec3Settings& tFirst, const Settings& tSecond)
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


// What the function below fills in, seen as the words that it writes.
struct Variant_140F6BE80
{
    int nType;                          // 0x00
    void* p08;
    void* p10;
    void* p18;
    void* p20;
    void* p28;
    void* p30;
    void* p38;
    void* p40;
    void* p48;
    int n50;
    void* p58;
    void* pStorage;                     // 0x60
    int nValue68;                       // 0x68
    int nPad6C;
    int nValue70;                       // 0x70
    int nPad74;
    unsigned long long aInline[2];      // 0x78
};

// The settings of a number member with a smallest value. Defined here because link-time code knew that it leaves r9 alone.
// 0x0000000140F6BE80
static __declspec(noinline) Variant_140F6BE80* sub_0000000140F6BE80(Variant_140F6BE80* pThis, const int* pValue)
{
    pThis->nType = 0;
    unsigned long long* pInline = pThis->aInline;
    pThis->pStorage = pInline;
    pInline[0] = 0;
    pInline[1] = 0;
    pThis->p48 = nullptr;
    pThis->n50 = 0;
    pThis->p58 = nullptr;
    pThis->nValue68 = *pValue;
    pThis->p08 = nullptr;
    pThis->p10 = nullptr;
    pThis->p18 = nullptr;
    pThis->p20 = nullptr;
    pThis->p28 = nullptr;
    pThis->p30 = nullptr;
    pThis->p38 = nullptr;
    pThis->p40 = nullptr;
    pThis->nType = 1;
    return pThis;
}

// The settings of a number member that starts with a value.
// 0x0000000140F6BE30
static __declspec(noinline) Variant_140F6BE80* sub_0000000140F6BE30(Variant_140F6BE80* pThis, const int* pValue)
{
    pThis->nType = 0;
    unsigned long long* pInline = pThis->aInline;
    pThis->pStorage = pInline;
    pInline[0] = 0;
    pInline[1] = 0;
    pThis->p48 = nullptr;
    pThis->n50 = 0;
    pThis->p58 = nullptr;
    pThis->nValue70 = *pValue;
    pThis->p08 = nullptr;
    pThis->p10 = nullptr;
    pThis->p18 = nullptr;
    pThis->p20 = nullptr;
    pThis->p28 = nullptr;
    pThis->p30 = nullptr;
    pThis->p38 = nullptr;
    pThis->p40 = nullptr;
    pThis->nType = 4;
    return pThis;
}

// The same two for a value at hand; they build the settings in the place they get.
__forceinline NumberSettings& StartAt(float tValue, NumberSettings&& tPlace = NumberSettings()) { return *(NumberSettings*)sub_0000000140F6BE30((Variant_140F6BE80*)&tPlace, (const int*)&tValue); }
__forceinline NumberSettings& AtLeast(float tValue, NumberSettings&& tPlace = NumberSettings()) { return *(NumberSettings*)sub_0000000140F6BE80((Variant_140F6BE80*)&tPlace, (const int*)&tValue); }

// Registers the class with its reflected members.
// 0x0000000140F00BB0
ClassInfo* sub_0000000140F00BB0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleEffect";
    pClass->nSize = 0x170;
    pClass->szCategory = "Internal";
    AddFirst<Member1>(pClass, "LayerGraph", pObject + 0x50)
        ->Apply(Settings((void*)sub_00000001400A8580))
        ->Add<Member2>("LayerGraphCompileCaches", pObject + 0x58)
        ->Add<Member3>("Templates", pObject + 0x68)
        ->Apply(Settings((void*)sub_0000000140F02D00))
        ->Add<Member4>("AttributeFlatList", pObject + 0x78)
        ->Apply(Settings((void*)sub_00000001407E9260))
        ->Category("Bounds")
        ->Add<Member5>("BoundsMode", pObject + 0x80)
        ->Apply(CalledSettings(2, 0).With<CalledSettings>(CalledSettings("None", 0)).With<CalledSettings>(CalledSettings("ExplicitWorld", 1)).With<IntSettings>(HelperFreedSettings("ExplicitLocal", 2)).With<IntSettings>(Settings("Determines if the effect instance will store explicit static bounds for culling inside the game-engine.")))
        ->sub_0000000140F06F30("StaticBoundsMin", pObject + 0x84)
        ->Apply(Vec3Settings(Vec3(-0.1f)) << Settings((void*)sub_00000001400A8580) << Settings((Handler38*)sub_0000000140F02D20) << Settings("Min xyz corner of the bounding box"))
        ->sub_0000000140F06F30("StaticBoundsMax", pObject + 0x90)
        ->Apply(Vec3Settings(Vec3(0.1f)) << Settings((void*)sub_00000001400A8580) << Settings((Handler38*)sub_0000000140F02D20) << Settings("Max xyz corner of the bounding box"))
        ->Category("LOD")
        ->Add<Member_140F079B0>("LODMetricOverride", pObject + 0x9C)
        ->Apply(Settings("If enabled, will override the default LOD metrics for all layers which do not have an explicit LOD override. Otherwise, will use the project default settings"))
        ->Add<Member_140F07A50>("LODDistanceMin", pObject + 0xA0)
        ->Apply(StartAt(-1.0f).With(Settings(17)).With(Settings((Handler38*)sub_0000000140F02D40)).With(Settings("Distance below which the LOD level is at highest detail (lod = 0.0).\nA negative value will use the project default.")))
        ->Add<Member_140F07A50>("LODDistanceMax", pObject + 0xA4)
        ->Apply(StartAt(-1.0f).With(Settings(17)).With(Settings((Handler38*)sub_0000000140F02D40)).With(Settings("Distance above which the LOD level is at lowest detail (lod = 1.0).\nA negative value will use the project default.")))
        ->Category("Prewarm")
        ->Add<Member_140F079B0>("EnablePrewarm", pObject + 0xA8)
        ->Apply(SwitchSettings(false).With(Settings("Enable the effect prewarm.")))
        ->Add<Member_140F07A50>("PrewarmTime", pObject + 0xAC)
        ->Apply(StartAt(0.0f).With(AtLeast(0.0f)).With(Settings((Handler38*)sub_0000000140F02D30)).With(Settings("Default prewarm time when starting the effect.\n(Can be overridden in-engine)")))
        ->Add<Member_140F07A50>("PrewarmMaxTickDelta", pObject + 0xB0)
        ->Apply(StartAt(0.2f).With(AtLeast(0.001f)).With(Settings((Handler38*)sub_0000000140F02D30)).With(Settings("Maximum delta time used to subdivide and compute the first frame to prewarm the effect.")))
        ->Add<IntMember>("PrewarmMaxTickCount", pObject + 0xB4)
        ->sub_0000000140F072E0(IntSettings(2, 10).With<IntSettings>(IntSettings(0, 1)).With<IntSettings>(Settings((Handler38*)sub_0000000140F02D30)).With<IntSettings>(Settings("Maximum subdivisions to prewarm the effect.\nIf the maximum subdivisions isn't enough to prewarm the default time with the maximum delta time, the maximum delta time will be grown accordingly.")));
    pClass->Finish(pObject);
    return pClass;
}
