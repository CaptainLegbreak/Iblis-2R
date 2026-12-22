typedef void* (*Alloc_141DE7268)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern Alloc_141DE7268 g_0000000141DE7268;   // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x00000001407E2F70
// iblis: differs called the way the allocation hook is called, since it stands in for the hook

// The allocation hook when one is installed, the default allocator otherwise.
inline void* AllocateObject(unsigned long long nSize, unsigned long long nAlignment, int nFlags = 0)
{
    return g_0000000141DE7268 ? g_0000000141DE7268(nSize, nAlignment, nFlags) : sub_00000001407E2F70(nSize, nAlignment, nFlags);
}
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }

struct MemberInfo;

// Describes one reflected class: its name, category, size and list of members.
struct ClassInfo
{
    const char* szName;                 // 0x00
    const char* szCategory;             // 0x08
    long long n10;                      // 0x10
    int nSize;                          // 0x18
    int n1C;                            // 0x1C
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38

    ClassInfo() : szCategory("General"), n10(-1), n1C(0), p20(0), p28(0), p30(0), p38(0) {}

    void AddMember(MemberInfo* pMember);   // 0x00000001407ECDB0
    void Finish(void* pObject);   // 0x00000001407ECE20
};

inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}

extern const void* const g_00000001417320E0[];   // 0x00000001417320E0

// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    const void* pVtbl;                  // 0x00
    int nKind;                          // 0x08
    void* pValue;                       // 0x10
    void* pTraits;                      // 0x18
    ClassInfo* pClass;                  // 0x20
    int nIndex;                         // 0x28
    const char* szName;                 // 0x30
    const char* szCategory;             // 0x38

    MemberInfo() {}
    MemberInfo(int nKindIn, ClassInfo* pClassIn, const char* szNameIn, void* pValueIn, void* pTraitsIn)
        : pVtbl(g_00000001417320E0), nKind(nKindIn), pValue(pValueIn), pTraits(pTraitsIn), pClass(pClassIn), nIndex(-1),
          szName(szNameIn), szCategory(pClassIn ? pClassIn->szCategory : 0)
    {
    }

    MemberInfo* sub_0000000140F789B0(const char* szName, void* pValue);   // 0x0000000140F789B0
    template <class T>
    MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

// Adds a class's first member.
template <class T>
inline MemberInfo* AddFirst(ClassInfo* pClass, const char* szName, void* pValue)
{
    void* pMemory = AllocateObject(sizeof(T), 8);
    MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
    pClass->AddMember(pMember);
    return pMember;
}

// A list: its elements, how many it holds and how many fit.
struct Storage
{
    void* pData;                        // 0x00
    unsigned int nCount;                // 0x08
    unsigned int nCapacity;             // 0x0C
    Storage() : pData(0), nCount(0), nCapacity(0) {}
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
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
    void* p48;                          // 0x48
    int n50;                            // 0x50
    void* p58;                          // 0x58
    Storage* pStorage;                  // 0x60
    Slot aSlots[2];                     // 0x68
    void* p78;                          // 0x78
    Storage tStorage;                   // 0x80

    Traits80() : n00(0), p08(0), p10(0), p18(0), p20(0), p28(0), p30(0), p38(0), p40(0), p48(0), n50(0), p58(0), pStorage(&tStorage), p78(0) {}
};

extern const void* const g_00000001417AFC40[];   // 0x00000001417AFC40
extern char g_0000000141E0EE48[];   // 0x0000000141E0EE48
// Stands in for the compiler's vtable store: the derived vtable is in place before the settings are constructed.
struct LayerCacheMemberBase : MemberInfo
{
    LayerCacheMemberBase(ClassInfo* pClass, const char* szName, void* pValue, void* pTraits)
        : MemberInfo(0x13, pClass, szName, pValue, pTraits)
    {
        pVtbl = g_00000001417AFC40;
    }
};

struct LayerCacheMember : LayerCacheMemberBase
{
    Traits80 tTraits;                    // 0x40

    LayerCacheMember(ClassInfo* pClass, const char* szName, void* pValue)
        : LayerCacheMemberBase(pClass, szName, pValue, &tTraits)
    {
        tTraits.p48 = g_0000000141E0EE48;
    }
};

// Registers the class with its reflected members.
// 0x0000000140F77E50
ClassInfo* sub_0000000140F77E50(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CLayerGraphCompileCache_LayerSlot";
    pClass->nSize = 0x78;
    pClass->szCategory = "Internal";
    MemberInfo* pLast = AddFirst<LayerCacheMember>(pClass, "LayerCache", pObject + 0x50);
    pLast = pLast->sub_0000000140F789B0("ParentEventSlots", pObject + 0x58);
    pLast = pLast->sub_0000000140F789B0("EventSlots", pObject + 0x68);
    pClass->Finish(pObject);
    return pClass;
}
