struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pSection);

struct Owner_1407EEF60;
extern Owner_1407EEF60* g_0000000141DEA108;   // 0x0000000141DEA108
extern CRITICAL_SECTION g_0000000141E2A238;   // 0x0000000141E2A238
extern long long g_0000000141E0EDA8;   // 0x0000000141E0EDA8
extern long long g_0000000141E0EDB8;   // 0x0000000141E0EDB8
void sub_00000001407EEF60(void* pUnused, void* pFirst, void* pSecond, void* pThird);   // 0x00000001407EEF60

typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268;   // 0x0000000141DE7268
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

// One reflected member. Its fluent operators add the next member to the same class and return it.
struct MemberInfo
{
    char aUnk00[0x20];
    ClassInfo* pClass;                  // 0x20

    template <class T>
    MemberInfo* Add(const char* szName, void* pValue)
    {
        void* pMemory = AllocateObject(sizeof(T), 8);
        MemberInfo* pMember = pMemory ? new (pMemory) T(pClass, szName, pValue) : 0;
        pClass->AddMember(pMember);
        return pMember;
    }
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
bool sub_00000001400A8580();   // 0x00000001400A8580

#include <emmintrin.h>
struct Pair_1407EED70
{
    void* p0;   // 0x00
    void* p8;   // 0x08
};
// The optional settings of a member; the constructor fills in the first pair alone. Not original: the empty pairs are cleared
// with SSE stores, from the zeros the original used.
struct Settings_140F66BD0
{
    unsigned int nFlags;            // 0x00
    Pair_1407EED70 tPair08;         // 0x08
    Pair_1407EED70 tPair18;         // 0x18
    Pair_1407EED70 tPair28;         // 0x28
    Pair_1407EED70 tPair38;         // 0x38
    void* p48;                      // 0x48
    int n50;                        // 0x50
    Pair_1407EED70 tPair58;         // 0x58

    Settings_140F66BD0() : nFlags(0), p48(0), n50(0)
    {
        const __m128i tNone18 = {};
        _mm_storeu_si128((__m128i*)&tPair18, tNone18);
        const __m128i tNone28 = {};
        _mm_storeu_si128((__m128i*)&tPair28, tNone28);
        const __m128i tNone38 = {};
        _mm_storeu_si128((__m128i*)&tPair38, tNone38);
        _mm_storeu_si128((__m128i*)&tPair58, tNone38);
        void* p = sub_00000001403264A0(0);
        tPair08.p8 = (void*)sub_00000001400A8580;
        tPair08.p0 = p;
    }
};
struct Settings_1407EED70;
void sub_00000001407EED70(Settings_1407EED70* pThis, const Settings_1407EED70* pOther);   // 0x00000001407EED70

struct sub_0000000140F69A60 : MemberInfo
{
    char aUnk28[0xB0];

    sub_0000000140F69A60(ClassInfo* pClass, const char* szName, void* pValue);   // 0x0000000140F69A60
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

inline bool IsTrackerActive()
{
    EnterCriticalSection(&g_0000000141E2A238);
    bool bActive = g_0000000141DEA108 != nullptr;
    LeaveCriticalSection(&g_0000000141E2A238);
    return bActive;
}

// Describes the class for the tracker.
inline ClassInfo* DescribeClass(char* pObject)
{
    ClassInfo* pClass = NewClassInfo();
    pClass->szName = "CParticleNodePinOut";
    pClass->nSize = 0x80;
    pClass->szCategory = "Internal";
    MemberInfo* pMember = AddFirst<sub_0000000140F69A60>(pClass, "ConnectedPins", pObject + 0x70);
    Settings_140F66BD0 tSettings;
    sub_00000001407EED70((Settings_1407EED70*)((char*)pMember + 0x40), (const Settings_1407EED70*)&tSettings);
    pClass->Finish(pObject);
    return pClass;
}

// Registers the object under its class's description, made on first use. The tracker's first argument is one it never reads.
// 0x0000000140F66BD0
void sub_0000000140F66BD0(char* pObject)
{
    if (IsTrackerActive())
    {
        ClassInfo* pClass = (ClassInfo*)g_0000000141E0EDA8;
        if (!pClass)
            pClass = DescribeClass(pObject);
        sub_00000001407EEF60(nullptr, pClass, (void*)g_0000000141E0EDB8, pObject);
    }
}
