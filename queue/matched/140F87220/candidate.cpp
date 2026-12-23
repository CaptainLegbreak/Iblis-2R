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

struct Member_140F78AC0 : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    Member_140F78AC0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F78AC0
};

struct StringMember : MemberInfo
{
    char aUnk40[0x90];                  // 0x40

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA4E0
};

struct Member_1407EA6A0 : MemberInfo
{
    char aUnk40[0x98];                  // 0x40

    Member_1407EA6A0(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407EA6A0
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
struct CProjectSettingsGeneral : Base_1, Base_2
{
    bool sub_0000000140F88AF0();   // 0x0000000140F88AF0
    bool sub_0000000140F88B50();   // 0x0000000140F88B50
    bool sub_0000000140F88BB0();   // 0x0000000140F88BB0
    bool sub_0000000140F88C10();   // 0x0000000140F88C10
    bool sub_0000000140F88C70();   // 0x0000000140F88C70
    bool sub_0000000140F88CD0();   // 0x0000000140F88CD0
    bool sub_0000000140F88D30();   // 0x0000000140F88D30
    // Another function with the same code; the linker folded the two into one.
    bool sub_0000000140F88D30_2();   // 0x0000000140F88D30
};
typedef bool (CProjectSettingsGeneral::*MemberCall)();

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

// A flag that some members carry; what it does is not known.
enum Mark { HIDDEN = 16 };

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
    explicit __forceinline Settings(Mark) : nFlags(0)
    {
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        p48 = 0;
        n50 = 0;
        szCaption = 0;
        p60 = 0;
        nFlags = HIDDEN;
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

    explicit __forceinline Settings(int n) : nFlags(0)
    {
        tHandler08.Clear();
        tHandler18.Clear();
        tHandler28.Clear();
        tHandler38.Clear();
        p48 = 0;
        n50 = n;
        szCaption = 0;
        p60 = 0;
        nFlags = 8;
    }

    // These settings joined with others, as a new object.
    Settings With(const Settings& tOther) const
    {
        Settings tResult(*this);
        sub_00000001407EED70((Settings_1407EED70*)&tResult, (const Settings_1407EED70*)&tOther);
        return tResult;
    }
};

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
    Text() { pData = 0; }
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

// A text that the settings hold, copied out of line.
struct TextLimit : TextRef
{
    TextLimit(const TextLimit& tOther);   // 0x0000000140614030
};

// The smallest and the largest.
struct TextLimits
{
    TextLimit a[2];
};

// The same copied in place.
struct TextStart : TextRef
{
    TextStart(const TextStart& tOther)
    {
        pData = tOther.pData;
        if (pData)
            pData->nRefs++;
    }
};

// The names an editor shows for some of the values.
struct TextEntries
{
    void* pEntries;                     // 0x00
    unsigned int nEntries;              // 0x08
    unsigned int nCapacity;             // 0x0C

    TextEntries(const TextEntries& tOther);   // 0x0000000140F69890
};

// The settings of a text member: its limits, the text it starts with and named values.
struct TextSettings : Settings
{
    TextLimits tLimits;                 // 0x68
    TextStart tStart;                   // 0x78
    TextEntries tEntries;               // 0x80

    TextSettings();   // 0x00000001407EA790
    __forceinline explicit TextSettings(const char* szStart) : TextSettings(Text(szStart)) {}
    __forceinline explicit TextSettings(const Text& tStartIn) : TextSettings()
    {
        tStart.Assign(tStartIn.pData);
        nFlags = 4;
    }
    __forceinline TextSettings(const TextSettings& tOther) : Settings(tOther), tLimits(tOther.tLimits), tStart(tOther.tStart), tEntries(tOther.tEntries) {}
    ~TextSettings();   // 0x00000001407E9E90
};

// These settings joined with others, as a new object.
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

// Registers the class with its reflected members.
// 0x0000000140F87220
ClassInfo* sub_0000000140F87220(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CProjectSettingsGeneral";
    pClass->nSize = 0xB8;
    pClass->szCategory = "Project";
    AddFirst<Member_140F78AC0>(pClass, "ProjectName", pObject + 0x58)
        ->Apply(Settings(25).With(Settings("Name of the project")))
        ->Add<Member_140F78AC0>("ProjectDescription", pObject + 0x60)
        ->Apply(Settings("Description of the project"))
        ->Add<StringMember>("RootDir", pObject + 0x68)
        ->Apply(TextSettings(Text()) << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88AF0) << Settings("Root of the project relative to this project-settings file"))
        ->Category("Paths")
        ->Add<StringMember>("PresetsDir", pObject + 0x70)
        ->Apply(TextSettings("Editor/Presets") << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88B50) << Settings("Directory for preset files (relative to pack Root Dir)"))
        ->Add<StringMember>("AnimationTracksDir", pObject + 0x78)
        ->Apply(TextSettings("Editor/AnimationTracks") << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88BB0) << Settings("Directory for animation tracks (relative to pack Root Dir)"))
        ->Add<StringMember>("ThumbnailsDir", pObject + 0x80)
        ->Apply(TextSettings("Editor/Thumbnails") << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88C10) << Settings("All asset thumbnails will be stored in this directory, mirroring file hierarchy (relative to pack Root Dir)\nSet an empty string to have the thumbnails next to the resources they belong to"))
        ->Add<StringMember>("LibraryDir", pObject + 0x88)
        ->Apply(TextSettings("Library") << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88C70) << Settings("Directory for libraries (relative to pack Root Dir)"))
        ->Add<StringMember>("RuntimeConfigsDir", pObject + 0x90)
        ->Apply(TextSettings("Config") << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88CD0) << Settings("Directory for config files (relative to pack Root Dir)"))
        ->Add<StringMember>("DocumentationDir", pObject + 0x98)
        ->Apply(TextSettings("Documentation") << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88D30) << Settings("Directory for generated documentation files (relative to pack Root Dir)\nSet an empty string to have the documentation files next to the resources they belong to"))
        ->Add<StringMember>("EditorCacheDir", pObject + 0xA0)
        ->Apply(TextSettings("Editor/Cache") << Settings(HIDDEN) << Settings(HANDLER08, &CProjectSettingsGeneral::sub_0000000140F88D30_2) << Settings("Directory for editor cache files (relative to pack Root Dir)\nSet an empty string to have the cache files next to the resources they belong to"))
        ->Category("Internal")
        ->Add<Member_1407EA6A0>("ExternalResourcesPathList", pObject + 0xA8)
        ->Apply(Settings("Path for external resources."));
    pClass->Finish(pObject);
    return pClass;
}
