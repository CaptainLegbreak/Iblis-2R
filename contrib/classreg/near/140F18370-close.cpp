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

    __forceinline MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_0000000141645A60), nKind(nKindIn), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
    }

    // Joins the settings with the member's own.
    MemberInfo* Apply(const struct Settings& tSettings)
    {
        sub_000000014077DC50((Settings_14077DC50*)((char*)this + 0x40), (const Settings_14077DC50*)&tSettings);
        return this;
    }

    // Joins the settings of a whole number member with this one's.
    MemberInfo* sub_0000000140E82FB0(const struct IntSettings& tOther);   // 0x0000000140E82FB0
    // The same where the compiler put it in place.
    __forceinline MemberInfo* ApplyHere(const struct IntSettings& tOther);

    // Joins the settings of a number member with this one's.
    MemberInfo* Apply(const struct IntSettings& tSettings)
    {
        sub_0000000140E837C0((struct Settings_140E837C0*)((char*)this + 0x40), (struct Settings_140E837C0*)&tSettings);
        return this;
    }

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

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407793C0
};

struct IntMember : MemberInfo
{
    char aUnk40[0x88];                  // 0x40

    IntMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140779430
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
void sub_0000000140F18F70();   // 0x0000000140F18F70
void sub_00000001408DCD68();   // 0x00000001408DCD68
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
        tHandler08.Set(sub_00000001402DCFB0(0), pfnCall);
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
            { const Entry* p = (const Entry*)(unsigned long long)&tEntry; new (pSlot) Entry(*p); }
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

__forceinline MemberInfo* MemberInfo::ApplyHere(const IntSettings& tOther)
{
    ((IntSettings*)((char*)this + 0x40))->Join(tOther);
    return this;
}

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
    explicit Text(const char* szText);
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

Text sub_00000001407737E0(const char* szText);   // 0x00000001407737E0
inline Text::Text(const char* szText)
{
    Text tNew;
    Text* p = &tNew;
    Text** pp = &p;
    **pp = sub_00000001407737E0(szText);
    pData = (**pp).pData;
    (**pp).pData = 0;
}

struct TextSettings;
TextSettings operator<<(const TextSettings& tFirst, const Settings& tSecond);   // 0x0000000140EE53A0

// The settings of a text member: its limits, the text it starts with and named values.
struct TextSettings : Settings
{
    TextRef aLimits[3];                 // 0x68: the smallest, the largest and the one it starts with
    void* pEntries;                     // 0x80
    unsigned int nEntries;              // 0x88
    unsigned int nCapacity;             // 0x8C

    explicit TextSettings(const char* szStart) : TextSettings(Text(szStart)) {}
    TextSettings();   // 0x0000000140779670
    explicit TextSettings(const Text& tStart) : TextSettings()
    {
        aLimits[2].Assign(tStart.pData);
        nFlags = 4;
    }
    ~TextSettings();   // 0x0000000140778D70
};
struct Settings_140EE5870;
void sub_0000000140EE5870(Settings_140EE5870* pThis, Settings_140EE5870* pOther);   // 0x0000000140EE5870
inline MemberInfo* MemberInfo::Apply(const TextSettings& tSettings)
{
    sub_0000000140EE5870((Settings_140EE5870*)((char*)this + 0x40), (Settings_140EE5870*)&tSettings);
    return this;
}

// Registers the class with its reflected members.
// 0x0000000140F18370
ClassInfo* sub_0000000140F18370(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodeSamplerData_Audio";
    pClass->nSize = 0x158;
    pClass->szCategory = "Audio";
    AddFirst<StringMember>(pClass, "ChannelGroup", pObject + 0x148)
        ->Apply(TextSettings(("Master")) << Settings((void*)sub_0000000140F18F70) << Settings("Name of the channel group the spectrum analyzer should listen to. By default, set to the master channel (global)"))
        ->Add<IntMember>("Mode", pObject + 0x150)
        ->ApplyHere(IntSettings(2, 1).With(IntSettings("Waveform", 0)).With(IntSettings("Spectrum", 1)).With(Settings((void*)sub_00000001408DCD68)).With(Settings("Tells the sampler what to sample<ul><li><c>Spectrum</c>: will sample the frequency spectrum of the audio channel</li><li><c>Waveform</c>: will sample the raw audio waveform</li></ul>")));
    pClass->Finish(pObject);
    return pClass;
}
