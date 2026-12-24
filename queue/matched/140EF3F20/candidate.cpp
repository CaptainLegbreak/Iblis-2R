// iblis: std:c++17
typedef void* (*Alloc_141CF8060)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141CF8060 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141CF8060 ? g_0000000141CF8060(nSize, nAlignment, nFlags) : sub_0000000140771E50(nSize, nAlignment, nFlags);
}
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

struct MemberInfo;

// Describes one reflected class: its name, category, size and list of members.
struct Place
{
    int nValue;
    Place() : nValue(-1) {}
};
struct MemberList
{
    void* pData;                        // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C

    MemberList() : pData(0), nSize(0), nCapacity(0) {}
};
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

struct MemberInfo;
template <class T>
__forceinline MemberInfo* Create(ClassInfo* const& pClass, const char* const& szName, void* const& pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    return pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
}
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
        : pVtbl(g_0000000141645A60), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
        tKind.nValue = nKindIn;
    }

    // The same for a member that follows another.
    __forceinline MemberInfo(int nKindIn, bool bList, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_0000000141645A60), tKind{ nKindIn | 0x80000000 }, pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), tIndex(-1), szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0) {}

    MemberInfo* sub_0000000140778BF0(const char* szName, void* pValue);   // 0x0000000140778BF0
    MemberInfo* sub_0000000140EF2720(const char* szName, void* pValue);   // 0x0000000140EF2720
    template <class T>
    __forceinline MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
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
    Slot();   // 0x0000000140772850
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

extern const char g_0000000141668D70[];   // 0x0000000141668D70
extern long long g_0000000141D1FC98;   // 0x0000000141D1FC98
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member1Base : MemberInfo
{
    __forceinline Member1Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141668D70;
    }
};

struct Member1 : Member1Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member1(ClassInfo* pClass, const char* szName, void* pValue)
        : Member1Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141D1FC98;
    }
};

extern const char g_0000000141668D70_Second[];   // 0x0000000141668D70
extern long long g_0000000141D1FC68;   // 0x0000000141D1FC68
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member2Base : MemberInfo
{
    __forceinline Member2Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141668D70_Second;
    }
};

struct Member2 : Member2Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member2(ClassInfo* pClass, const char* szName, void* pValue)
        : Member2Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141D1FC68;
    }
};

extern const char g_0000000141668D70_Third[];   // 0x0000000141668D70
extern long long g_0000000141D1FC70;   // 0x0000000141D1FC70
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member3Base : MemberInfo
{
    __forceinline Member3Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141668D70_Third;
    }
};

struct Member3 : Member3Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member3(ClassInfo* pClass, const char* szName, void* pValue)
        : Member3Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141D1FC70;
    }
};

extern const char g_0000000141668D70_Fourth[];   // 0x0000000141668D70
extern long long g_0000000141D1FC78;   // 0x0000000141D1FC78
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct Member4Base : MemberInfo
{
    __forceinline Member4Base(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, true, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_0000000141668D70_Fourth;
    }
};

struct Member4 : Member4Base
{
    Traits88 tTraits;                    // 0x40

    __forceinline Member4(ClassInfo* pClass, const char* szName, void* pValue)
        : Member4Base(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = &g_0000000141D1FC78;
    }
};

// Registers the class with its reflected members.
// 0x0000000140EF3F20
ClassInfo* sub_0000000140EF3F20(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CLayerGraphCompileCache";
    pClass->nSize = 0xB0;
    pClass->szCategory = "Internal";
    MemberInfo* pLast = AddFirst<StringMember>(pClass, "BuildVersionName", pObject + 0x50);
    pLast = pLast->sub_0000000140778BF0("EntryPointID", pObject + 0x58);
    pLast = pLast->Add<Member1>("EntrySlots", pObject + 0x60);
    pLast = pLast->Add<Member2>("LayerSlots", pObject + 0x80);
    pLast = pLast->Add<Member3>("EventSlots", pObject + 0x70);
    pLast = pLast->Add<Member4>("BroadSlots", pObject + 0x90);
    pLast = pLast->sub_0000000140EF2720("CoordinateSystem", pObject + 0xA0);
    pClass->Finish(pObject);
    return pClass;
}
