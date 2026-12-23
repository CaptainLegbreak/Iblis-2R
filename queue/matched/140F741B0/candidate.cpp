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
struct Kind
{
    unsigned int nValue;                // 0x00

    void Set(int nKind, bool bList)
    {
        nValue = nKind;
        if (bList)
            nValue |= 0x80000000;
    }
};

struct Settings_140F07AF0;
void sub_0000000140F07AF0(Settings_140F07AF0* pThis, Settings_140F07AF0* pOther);   // 0x0000000140F07AF0

// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    Kind tKind;                         // 0x08
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    Guid tIndex;                        // 0x28
    const char* szName;                 // 0x30
    const char* szCategory;             // 0x38

    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_00000001417320E0), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
        tKind.nValue = nKindIn;
    }

    // The same for a member whose settings come right after it.
    __forceinline MemberInfo(ClassInfo* pClassIn, const char* szNameIn, int nKindIn, bool bList, void* pValueIn)
    {
        pVtbl = g_00000001417320E0;
        pValue = pValueIn;
        if (bList)
            tKind.nValue = nKindIn | 0x80000000;
        else
            tKind.nValue = nKindIn;
        szName = szNameIn;
        pTraits = this + 1;
        pClass = pClassIn;
        tIndex.nValue = -1;
        szCategory = pClassIn ? pClassIn->szCategory : 0;
    }

    // The same for a member that follows another.
    __forceinline MemberInfo(int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_00000001417320E0), tKind{ (unsigned int)nKindIn | (bList ? 0x80000000u : 0u) }, pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1), szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0) {}

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_00000001407EED70((Settings_1407EED70*)((char*)this + 0x40), (const Settings_1407EED70*)&tSettings);
        return this;
    }

    MemberInfo* sub_0000000140F76A50(const char* szName, void* pValue);   // 0x0000000140F76A50
    // Joins the settings of a number member with this one's.
    MemberInfo* Apply(const struct IntSettingsData& tSettings)
    {
        sub_0000000140F07AF0((struct Settings_140F07AF0*)((char*)this + 0x40), (struct Settings_140F07AF0*)&tSettings);
        return this;
    }

    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct Member_140F76CE0 : MemberInfo
{
    char aUnk40[0xA8];                  // 0x40

    Member_140F76CE0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F76CE0
};

struct Member_1407EA6A0 : MemberInfo
{
    char aUnk40[0x98];                  // 0x40

    Member_1407EA6A0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA6A0
};

struct IntMember : MemberInfo
{
    char aUnk40[0x88];                  // 0x40

    IntMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA550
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

struct Member_140F07A50 : MemberInfo
{
    char aUnk40[0x88];                  // 0x40

    Member_140F07A50(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F07A50
};

template <class T>
__forceinline MemberInfo* Create(ClassInfo* const& pClass, const char* const& szName, void* const& pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
}
// Adds a class's first member.
template <class T>
__forceinline MemberInfo* AddFirst(ClassInfo* pClass, const char* szName, void* pValue)
{
    MemberInfo* pMember = Create<T>(pClass, szName, pValue);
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

extern const char g_0000000141755E28[];   // 0x0000000141755E28
extern long long g_0000000141E0EE30;   // 0x0000000141E0EE30
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28;
    }
};

struct Member1 : Member1Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member1(ClassInfo* pClass, const char* szName, void* pValue)
        : Member1Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EE30;
    }
};

extern const char g_0000000141755E28_Second[];   // 0x0000000141755E28
extern long long g_0000000141E0EDE8;   // 0x0000000141E0EDE8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member2Base : MemberInfo
{
    __forceinline Member2Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28_Second;
    }
};

struct Member2 : Member2Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member2(ClassInfo* pClass, const char* szName, void* pValue)
        : Member2Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EDE8;
    }
};

extern const char g_0000000141755E28_Third[];   // 0x0000000141755E28
extern long long g_0000000141E0EE80;   // 0x0000000141E0EE80
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member3Base : MemberInfo
{
    __forceinline Member3Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28_Third;
    }
};

struct Member3 : Member3Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member3(ClassInfo* pClass, const char* szName, void* pValue)
        : Member3Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EE80;
    }
};

extern const char g_0000000141755E28_Fourth[];   // 0x0000000141755E28
extern long long g_0000000141E0EE18;   // 0x0000000141E0EE18
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member4Base : MemberInfo
{
    __forceinline Member4Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28_Fourth;
    }
};

struct Member4 : Member4Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member4(ClassInfo* pClass, const char* szName, void* pValue)
        : Member4Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EE18;
    }
};

extern const char g_0000000141755E28_Fifth[];   // 0x0000000141755E28
extern long long g_0000000141E0EE58;   // 0x0000000141E0EE58
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member5Base : MemberInfo
{
    __forceinline Member5Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28_Fifth;
    }
};

struct Member5 : Member5Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member5(ClassInfo* pClass, const char* szName, void* pValue)
        : Member5Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EE58;
    }
};

extern const char g_0000000141755E28_Sixth[];   // 0x0000000141755E28
extern long long g_0000000141E0EE20;   // 0x0000000141E0EE20
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member6Base : MemberInfo
{
    __forceinline Member6Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28_Sixth;
    }
};

struct Member6 : Member6Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member6(ClassInfo* pClass, const char* szName, void* pValue)
        : Member6Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EE20;
    }
};

extern const char g_0000000141755E28_Seventh[];   // 0x0000000141755E28
extern long long g_0000000141E0EDC8;   // 0x0000000141E0EDC8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member7Base : MemberInfo
{
    __forceinline Member7Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28_Seventh;
    }
};

struct Member7 : Member7Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member7(ClassInfo* pClass, const char* szName, void* pValue)
        : Member7Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EDC8;
    }
};

extern const char g_0000000141755E28_Eighth[];   // 0x0000000141755E28
extern long long g_0000000141DE8050;   // 0x0000000141DE8050
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member8Base : MemberInfo
{
    __forceinline Member8Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755E28_Eighth;
    }
};

struct Member8 : Member8Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member8(ClassInfo* pClass, const char* szName, void* pValue)
        : Member8Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141DE8050;
    }
};

extern const char g_00000001417AFC40[];   // 0x00000001417AFC40
extern long long g_0000000141E0EE18;   // 0x0000000141E0EE18
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member9Base : MemberInfo
{
    __forceinline Member9Base(ClassInfo* pClass, const char* szName, void* pValue)
        : MemberInfo(pClass, szName, 0x13, false, pValue)
    {
        pVtbl = g_00000001417AFC40;
    }
};

struct Member9 : Member9Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member9(ClassInfo* pClass, const char* szName, void* pValue)
        : Member9Base(pClass, szName, pValue)
    {
        tTraits.p48 = &g_0000000141E0EE18;
    }
};

extern const char g_0000000141755EA8[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member10Base : MemberInfo
{
    __forceinline Member10Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x7, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755EA8;
    }
};

struct Member10 : Member10Base
{
    Traits78 tTraits;                    // 0x40

    __forceinline Member10(ClassInfo* pClass, const char* szName, void* pValue)
        : Member10Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

extern const char g_0000000141755EA8_Second[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member11Base : MemberInfo
{
    __forceinline Member11Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x7, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755EA8_Second;
    }
};

struct Member11 : Member11Base
{
    Traits78 tTraits;                    // 0x40

    __forceinline Member11(ClassInfo* pClass, const char* szName, void* pValue)
        : Member11Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

extern const char g_0000000141755EA8_Third[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member12Base : MemberInfo
{
    __forceinline Member12Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x7, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755EA8_Third;
    }
};

struct Member12 : Member12Base
{
    Traits78 tTraits;                    // 0x40

    __forceinline Member12(ClassInfo* pClass, const char* szName, void* pValue)
        : Member12Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

extern const char g_0000000141755EA8_Fourth[];   // 0x0000000141755EA8
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member13Base : MemberInfo
{
    __forceinline Member13Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x7, false, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141755EA8_Fourth;
    }
};

struct Member13 : Member13Base
{
    Traits78 tTraits;                    // 0x40

    __forceinline Member13(ClassInfo* pClass, const char* szName, void* pValue)
        : Member13Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = 0;
    }
};

struct Handler
{
    void* pObject;                      // 0x00
    void* pfnCall;                      // 0x08
    Handler() {}
    Handler(const Handler& tOther) : pObject(0), pfnCall(0) { pfnCall = tOther.pfnCall; pObject = tOther.pObject; }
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

    __forceinline explicit Settings(struct EntryArray* pEntries) : nFlags(0)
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
            new (pSlot) Entry(tEntry);
        return nIndex;
    }
    EntryArray(const EntryArray& tOther);   // 0x0000000140F07550
};

// The smallest and the largest value.
struct IntRange
{
    int aLimits[2];                     // 0x00
};

// The settings of a number member: its smallest and largest value and the step an editor changes it by.
struct alignas(16) IntSettingsData : Settings
{
    IntRange tRange;                    // 0x68
    int nStart;                         // 0x70
    EntryArray tEntries;                // 0x78

    __forceinline explicit IntSettingsData(int nStartIn) : Settings(&tEntries)
    {
        nStart = nStartIn;
        nFlags = 4;
    }
    __forceinline IntSettingsData(const char* szName, int nValue) : Settings(&tEntries) { tEntries.PushBack(Entry(szName, nValue)); }
    __forceinline IntSettingsData(const IntSettingsData& tOther)
        : Settings(tOther), tRange(tOther.tRange), nStart(tOther.nStart), tEntries(tOther.tEntries)
    {
    }
};

// Settings freed in place.
struct IntSettings : IntSettingsData
{
    __forceinline explicit IntSettings(int nStartIn) : IntSettingsData(nStartIn) {}
    __forceinline IntSettings(const char* szName, int nValue) : IntSettingsData(szName, nValue) {}
    __forceinline IntSettings(const IntSettings& tOther) : IntSettingsData(tOther) {}
    __forceinline IntSettings(const IntSettingsData& tOther) : IntSettingsData(tOther) {}
    __forceinline ~IntSettings()
    {
        if (tEntries.pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(tEntries.pData, 0);
            else
                sub_00000001407E3030(tEntries.pData, 0);
            tEntries.pData = 0;
        }
    }
};

// Settings freed through the destructor's own function, as the first three below are.
struct CalledSettings : IntSettingsData
{
    __forceinline explicit CalledSettings(int nStartIn) : IntSettingsData(nStartIn) {}
    __forceinline CalledSettings(const char* szName, int nValue) : IntSettingsData(szName, nValue) {}
    CalledSettings(const CalledSettings& tOther);
    ~CalledSettings();   // 0x00000001407EA2B0
};
CalledSettings operator<<(const CalledSettings& tFirst, const CalledSettings& tSecond);   // 0x0000000140F76B20

// The settings of a number member joined with others, as a new object.
// 0x0000000140F76B20
static __declspec(noinline) IntSettings operator<<(const IntSettingsData& tFirst, const IntSettingsData& tSecond)
{
    IntSettings tResult(tFirst);
    sub_0000000140F07AF0((Settings_140F07AF0*)&tResult, (Settings_140F07AF0*)&tSecond);
    return tResult;
}

// Registers the class with its reflected members.
// 0x0000000140F741B0
ClassInfo* sub_0000000140F741B0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CLayerCompileCache";
    pClass->nSize = 0x168;
    pClass->szCategory = "Internal";
    AddFirst<Member_140F76CE0>(pClass, "ConstantData", pObject + 0x50)
        ->Add<Member_140F76CE0>("RangeData", pObject + 0x60)
        ->Add<Member1>("Fields", pObject + 0x70)
        ->Add<Member2>("Attribs", pObject + 0x80)
        ->Add<Member3>("AttribSamplers", pObject + 0x90)
        ->Add<Member4>("Events", pObject + 0xA0)
        ->Add<Member5>("SpatialLayers", pObject + 0xB0)
        ->Add<Member6>("Samplers", pObject + 0xC0)
        ->Add<Member7>("Renderers", pObject + 0xD0)
        ->Add<Member8>("BlobCache_Backends", pObject + 0xE0)
        ->Add<Member_1407EA6A0>("StringTable", pObject + 0xF0)
        ->Add<Member9>("RootEvent", pObject + 0x100)
        ->Add<IntMember>("UsageFlags", pObject + 0x108)
        ->Add<Member_140F079B0>("HasEvolutionSideEffects", pObject + 0x10C)
        ->Add<Member_140F079B0>("NeedsEvolveOnDeath", pObject + 0x10D)
        ->Add<Member_140F079B0>("IsFrameSubdividable", pObject + 0x10E)
        ->Add<IntMember>("ActiveEvaluatorMask", pObject + 0x110)
        ->Add<IntMember>("WaitingState_Spawn", pObject + 0x114)
        ->Add<IntMember>("WaitingState_TimeVarying", pObject + 0x118)
        ->sub_0000000140F76A50("WaitingState_TimeFixed", pObject + 0x11C)
        ->Add<StringMember>("LayerName", pObject + 0x130)
        ->Add<Member10>("PreferredSimLocation", pObject + 0x138)
        ->Apply(CalledSettings(0) << CalledSettings("Auto", 0) << IntSettings("CPU", 1) << IntSettings("GPU", 2))
        ->Add<Member11>("PreferredStorageSize", pObject + 0x13C)
        ->Apply(IntSettings(0) << IntSettings("Auto", 0) << IntSettings("Tiny", 1) << IntSettings("Small", 2) << IntSettings("Medium", 3) << IntSettings("Large", 4))
        ->Add<Member12>("PreferredLocalization", pObject + 0x140)
        ->Apply(IntSettings(0) << IntSettings("Default", 0) << IntSettings("Localized", 1) << IntSettings("NotLocalized", 2))
        ->Add<IntMember>("FeatureFlags", pObject + 0x144)
        ->Add<IntMember>("RandomSeedModifier", pObject + 0x148)
        ->Add<Member_140F079B0>("LODMetricOverride", pObject + 0x14C)
        ->Add<Member_140F07A50>("LODDistanceMin", pObject + 0x150)
        ->Apply(Settings(17))
        ->Add<Member_140F07A50>("LODDistanceMax", pObject + 0x154)
        ->Apply(Settings(17))
        ->Add<Member13>("PrewarmPreferredSubdivision", pObject + 0x158)
        ->Apply(IntSettings(0) << IntSettings("Default", 0) << IntSettings("Enabled", 1) << IntSettings("Disabled", 2))
        ->Add<Member_140F07A50>("PrewarmMaxTickDelta", pObject + 0x15C)
        ->Add<IntMember>("PrewarmMaxTickCount", pObject + 0x160);
    pClass->Finish(pObject);
    return pClass;
}
