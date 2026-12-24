// iblis: std:c++17
typedef void* (*Alloc_141DE7268)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141DE7268 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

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

// An index that starts out as none.
struct Guid
{
    int nValue;                         // 0x00
    Guid() {}
    explicit Guid(int nValueIn) : nValue(nValueIn) {}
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

    // Names the category that the class's next members are listed under.
    MemberInfo* Category(const char* szNameIn)
    {
        pClass->szCategory = szNameIn;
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
extern long long g_0000000141E0EF28;   // 0x0000000141E0EF28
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
        tTraits.p48 = &g_0000000141E0EF28;
    }
};

extern const char g_00000001417AFC40_Second[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF58;   // 0x0000000141E0EF58
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member2Base : MemberInfo
{
    __forceinline Member2Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Second;
    }
};

struct Member2 : Member2Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member2(ClassInfo* pClass, const char* szName, void* pValue)
        : Member2Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF58;
    }
};

extern const char g_00000001417AFC40_Third[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF70;   // 0x0000000141E0EF70
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member3Base : MemberInfo
{
    __forceinline Member3Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Third;
    }
};

struct Member3 : Member3Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member3(ClassInfo* pClass, const char* szName, void* pValue)
        : Member3Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF70;
    }
};

extern const char g_00000001417AFC40_Fourth[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF68;   // 0x0000000141E0EF68
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member4Base : MemberInfo
{
    __forceinline Member4Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Fourth;
    }
};

struct Member4 : Member4Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member4(ClassInfo* pClass, const char* szName, void* pValue)
        : Member4Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF68;
    }
};

extern const char g_00000001417AFC40_Fifth[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF80;   // 0x0000000141E0EF80
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member5Base : MemberInfo
{
    __forceinline Member5Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Fifth;
    }
};

struct Member5 : Member5Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member5(ClassInfo* pClass, const char* szName, void* pValue)
        : Member5Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF80;
    }
};

extern const char g_00000001417AFC40_Sixth[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF60;   // 0x0000000141E0EF60
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member6Base : MemberInfo
{
    __forceinline Member6Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Sixth;
    }
};

struct Member6 : Member6Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member6(ClassInfo* pClass, const char* szName, void* pValue)
        : Member6Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF60;
    }
};

extern const char g_00000001417AFC40_Seventh[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF98;   // 0x0000000141E0EF98
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member7Base : MemberInfo
{
    __forceinline Member7Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Seventh;
    }
};

struct Member7 : Member7Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member7(ClassInfo* pClass, const char* szName, void* pValue)
        : Member7Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF98;
    }
};

extern const char g_00000001417AFC40_Eighth[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF50;   // 0x0000000141E0EF50
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member8Base : MemberInfo
{
    __forceinline Member8Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Eighth;
    }
};

struct Member8 : Member8Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member8(ClassInfo* pClass, const char* szName, void* pValue)
        : Member8Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF50;
    }
};

extern const char g_00000001417AFC40_Ninth[];   // 0x00000001417AFC40
extern long long g_0000000141E0EF18;   // 0x0000000141E0EF18
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member9Base : MemberInfo
{
    __forceinline Member9Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Ninth;
    }
};

struct Member9 : Member9Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member9(ClassInfo* pClass, const char* szName, void* pValue)
        : Member9Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EF18;
    }
};

extern const char g_00000001417AFC40_Tenth[];   // 0x00000001417AFC40
extern long long g_0000000141E0EFA0;   // 0x0000000141E0EFA0
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member10Base : MemberInfo
{
    __forceinline Member10Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40_Tenth;
    }
};

struct Member10 : Member10Base
{
    Traits80 tTraits;                    // 0x40

    __forceinline Member10(ClassInfo* pClass, const char* szName, void* pValue)
        : Member10Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141E0EFA0;
    }
};

// Registers the class with its reflected members.
// 0x0000000140F95BB0
ClassInfo* sub_0000000140F95BB0(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CProjectSettings";
    pClass->nSize = 0xA8;
    pClass->szCategory = "Project";
    AddFirst<Member1>(pClass, "General", pObject + 0x58)
        ->Add<Member2>("Scene", pObject + 0x60)
        ->Add<Member3>("LOD", pObject + 0x68)
        ->Add<Member4>("Constants", pObject + 0x70)
        ->Category("Assets")
        ->Add<Member5>("Assets", pObject + 0x78)
        ->Add<Member6>("Budgets", pObject + 0x80)
        ->Add<Member7>("Baking", pObject + 0x88)
        ->Category("Editor")
        ->Add<Member8>("Editor", pObject + 0x90)
        ->Add<Member9>("Features", pObject + 0x98)
        ->Add<Member10>("Documentation", pObject + 0xA0);
    pClass->Finish(pObject);
    return pClass;
}
