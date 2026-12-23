// iblis: std:c++17
#include <atomic>
#include <new>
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

struct MemberInfo;

// A member's place in the class's list, -1 for none.
struct Place
{
    unsigned int nValue;
    Place() : nValue(0xFFFFFFFF) {}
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

template <class T>
__forceinline T* Create(struct ClassInfo* const& pClass, const char* const& szName, void* const& pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
}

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

    // The same where the compiler put it in place.
    __forceinline MemberInfo* ApplyHere(const struct IntSettings& tOther);

    // Joins the settings of a text member with this one's.
    MemberInfo* Apply(const struct TextSettings& tSettings);
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        MemberInfo* pMember = Create<T>(pClass, szName, pValue);
        pClass->AddMember(pMember);
        return pMember;
    }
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
struct Owner_140F9C6A0 : Base_1, Base_2
{
    bool sub_000000014094E698();   // 0x000000014094E698
    bool sub_0000000140F9D2A0();   // 0x0000000140F9D2A0
};
typedef bool (Owner_140F9C6A0::*MemberCall)();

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

enum Handler08Tag { HANDLER08 };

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

    // Tells pfnCall of the changes; the object it is called on is none.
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
            { const Entry* p = (const Entry*)(unsigned long long)&tEntry; new (pSlot) Entry(*p); }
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

// The settings of a number member: its smallest and largest value and the step an editor changes it by.
struct IntSettings : Settings
{
    int aLimits[3];                     // 0x68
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

// A text's characters, shared between the strings that hold it.
struct TextData
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;             // 0x08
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
    explicit Text(const char* szText);
    __forceinline void Take(Text& t)
    {
        TextData* pMine = pData;
        pData = t.pData;
        t.pData = pMine;
        t.Assign(0);
    }
    __forceinline ~Text()
    {
        TextData* pOld = pData;
        if (pOld && pOld->nRefs-- == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
};

struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pString, const char* pText);   // 0x00000001407E4900
struct Raw
{
    TextData* pData;
    __forceinline ~Raw()
    {
        TextData* pOld = pData;
        if (pOld && pOld->nRefs-- == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
};
__forceinline Text::Text(const char* szText)
{
    pData = 0;
    if (szText && *szText)
    {
        Raw tRaw;
        Take(*(Text*)sub_00000001407E4900((String_1407E4900*)&tRaw, szText));
    }
}

TextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond);   // 0x0000000140F696D0
// iblis: differs the recorded body writes the settings through its first parameter; here they are returned by value, which passes the same registers

// The settings of a text member: its limits, the text it starts with and named values.
struct TextSettings : Settings
{
    TextRef aLimits[3];                 // 0x68: the smallest, the largest and the one it starts with
    void* pEntries;                     // 0x80
    unsigned int nEntries;              // 0x88
    unsigned int nCapacity;             // 0x8C

    explicit TextSettings(const char* szStart) : TextSettings(Text(szStart)) {}
    TextSettings();   // 0x00000001407EA790
    explicit TextSettings(const Text& tStart) : TextSettings()
    {
        aLimits[2].Assign(tStart.pData);
        nFlags = 4;
    }
    ~TextSettings();   // 0x00000001407E9E90
};
struct Settings_140F69BA0;
void sub_0000000140F69BA0(Settings_140F69BA0* pThis, Settings_140F69BA0* pOther);   // 0x0000000140F69BA0
inline MemberInfo* MemberInfo::Apply(const TextSettings& tSettings)
{
    sub_0000000140F69BA0((Settings_140F69BA0*)((char*)this + 0x40), (Settings_140F69BA0*)&tSettings);
    return this;
}

// Registers the class with its reflected members.
// 0x0000000140F9C6A0
ClassInfo* sub_0000000140F9C6A0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodeSamplerData_Audio";
    pClass->nSize = 0x158;
    pClass->szCategory = "Audio";
    AddFirst<StringMember>(pClass, "ChannelGroup", pObject + 0x148)
        ->Apply(TextSettings(("Master")) << Settings(HANDLER08, &Owner_140F9C6A0::sub_0000000140F9D2A0) << Settings("Name of the channel group the spectrum analyzer should listen to. By default, set to the master channel (global)"))
        ->Add<IntMember>("Mode", pObject + 0x150)
        ->ApplyHere(IntSettings(2, 1).With(IntSettings("Waveform", 0)).With(IntSettings("Spectrum", 1)).With(Settings(HANDLER08, &Owner_140F9C6A0::sub_000000014094E698)).With(Settings("Tells the sampler what to sample<ul><li><c>Spectrum</c>: will sample the frequency spectrum of the audio channel</li><li><c>Waveform</c>: will sample the raw audio waveform</li></ul>")));
    pClass->Finish(pObject);
    return pClass;
}
