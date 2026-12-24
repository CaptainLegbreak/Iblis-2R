typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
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

    void AddMember(MemberInfo* pMember);   // 0x000000014077BC90
    void Finish(void* pObject);   // 0x000000014077BD00
};

inline ClassInfo* NewClassInfo()
{
    void* pMemory = AllocateObject(sizeof(ClassInfo), 8);
    return pMemory ? new (pMemory) ClassInfo() : 0;
}

// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    char aUnk00[0x20];
    ClassInfo* pClass;                  // 0x20

    MemberInfo* sub_0000000140778BF0(const char* szName, void* pValue);   // 0x0000000140778BF0

    MemberInfo* sub_0000000140ED83A0(const char* szName, void* pValue);   // 0x0000000140ED83A0
    MemberInfo* sub_0000000140ED8130(const char* szName, void* pValue);   // 0x0000000140ED8130

    template <class T>
    MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

struct StringMember : MemberInfo
{
    char aUnk28[0xA8];

    StringMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x00000001407793C0
};

struct Member_140ED8D30 : MemberInfo
{
    char aUnk28[0x180];

    Member_140ED8D30(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140ED8D30
};

struct IntMember : MemberInfo
{
    char aUnk28[0xA0];

    IntMember(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140779430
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

// Registers the class with its reflected members.
// 0x0000000140EEAF30
ClassInfo* sub_0000000140EEAF30(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CLayerCompileCacheAttrib";
    pClass->nSize = 0x118;
    pClass->szCategory = "Internal";
    MemberInfo* pLast = AddFirst<StringMember>(pClass, "AttrName", pObject + 0x50);
    pLast = pLast->Add<Member_140ED8D30>("AttrDescription", pObject + 0x58);
    pLast = pLast->Add<IntMember>("AttrType", pObject + 0xA8);
    pLast = pLast->sub_0000000140778BF0("AttrDataSemantic", pObject + 0xAC);
    pLast = pLast->Add<IntMember>("AttrFlags", pObject + 0xB0);
    pLast = pLast->sub_0000000140ED83A0("AttrMinI4", pObject + 0xB4);
    pLast = pLast->sub_0000000140ED83A0("AttrMaxI4", pObject + 0xC4);
    pLast = pLast->sub_0000000140ED83A0("AttrDefaultValueI4", pObject + 0xD4);
    pLast = pLast->sub_0000000140ED8130("AttrMinF4", pObject + 0xE4);
    pLast = pLast->sub_0000000140ED8130("AttrMaxF4", pObject + 0xF4);
    pLast = pLast->sub_0000000140ED8130("AttrDefaultValueF4", pObject + 0x104);
    pClass->Finish(pObject);
    return pClass;
}
