// iblis: std:c++17
#include <new>
#include <cstring>
#include <initializer_list>

extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Counts
{
    virtual void* DeletingDestructor(unsigned int nFlags);
    virtual void* GetDeleter();
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long nUses;                    // 0x08
    volatile long nWeaks;                   // 0x0C
};
struct RegexMatcher;
template <class T> inline void Swap(T& a, T& b)
{
    T t = a;
    // non-original: an empty loop. It leaves no code, but without it the old counts are read before the new pair (plain, exchanged, by
    // reference and through a member of its own were tried).
    for (int nOnce = 1; nOnce; --nOnce) {}
    a = b;
    b = t;
}
inline void ReleaseCounts(Counts* pOld)
{
    if (pOld && _InterlockedExchangeAdd(&pOld->nUses, -1) == 1)
    {
        pOld->Destroy();
        if (_InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
    }
}
// A counted reference to the matcher that checks a kind of name.
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    Counts* pCounts;                        // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    __forceinline ~Shared() { ReleaseCounts(pCounts); }
    Shared(Shared&& tOther) : pObject(tOther.pObject), pCounts(tOther.pCounts)
    {
        tOther.pObject = nullptr;
        tOther.pCounts = nullptr;
    }
    __forceinline Shared& operator=(Shared&& tOther)
    {
        Shared t((Shared&&)tOther);
        Swap(pObject, t.pObject);
        Swap(pCounts, t.pCounts);
        return *this;
    }
};

typedef Shared<RegexMatcher> Matcher;

// What a name has to look like.
struct Rules
{
    const char* szName;                     // 0x00
    const char* szLetters;                  // 0x08
    unsigned long long nMinimum;            // 0x10
    unsigned long long nMaximum;            // 0x18
    bool b20;                               // 0x20
};

struct SharedVector_14025BD10;
void sub_000000014025BD10(SharedVector_14025BD10* pVector);   // 0x000000014025BD10

struct Matchers
{
    Matcher* pData;                         // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: storage not owned

    __forceinline Matchers(unsigned long long nCount)
    {
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        Matcher* const pItems = (Matcher*)pAllocator->Allocate(nCount * sizeof(Matcher), 16);
        for (Matcher* p = pItems, *pEnd = pItems + nCount; p != pEnd; ++p)
            new (p) Matcher();
        pData = pItems;
        nSize = nCount;
        nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    }
    __forceinline ~Matchers() { sub_000000014025BD10((SharedVector_14025BD10*)this); }
};
struct Range_1402DCD90;
struct Array_1402DCD90
{
    void* aData[3];

    Array_1402DCD90(const Range_1402DCD90& tRange);   // 0x00000001402DCD90
};
struct Array_1402DDB40
{
    void* aData[3];

    Array_1402DDB40(Array_1402DDB40&& tOther);   // 0x00000001402DDB40
};
struct MatcherArray
{
    void* aData[3];

    __forceinline MatcherArray(const Matchers& tRange) { new (this) Array_1402DCD90((const Range_1402DCD90&)tRange); }
    __forceinline MatcherArray(MatcherArray&& tOther) { new (this) Array_1402DDB40((Array_1402DDB40&&)tOther); }
    __forceinline ~MatcherArray() { sub_000000014025BD10((SharedVector_14025BD10*)this); }
};

// noalias: the link knew that the maker keeps no address of its result, so the moved-from matcher is known to be empty.
__declspec(noalias) Shared<RegexMatcher> sub_00000001412E4000(const Rules* pRules);   // 0x00000001412E4000

struct RulesArray
{
    Rules* pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: storage not owned

    __forceinline RulesArray(std::initializer_list<Rules> tRules) : pData(nullptr), nSize(0), nCapacity(0)
    {
        pData = (Rules*)sub_0000000140B3AC60()->Allocate(tRules.size() * sizeof(Rules), 16);
        nCapacity = tRules.size();
        memmove(pData, tRules.begin(), tRules.size() * sizeof(Rules));
        nSize = tRules.size();
    }
};
extern "C" __declspec(thread) int _Init_thread_epoch;
// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and isn't equal:
// the compiler takes the block behind a guard for one that hardly ever runs and doesn't derive its constants from a register that holds 0,
// where the retail build's profile did. It knows the block by the header's plain name, so the two helpers stand in a namespace here.
namespace crt
{
void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_000000014154C8D0();   // 0x000000014154C8D0
extern int g_00000001425325C8;   // 0x00000001425325C8
extern RulesArray g_00000001425325B0;   // 0x00000001425325B0
// iblis: differs its destructor reads only the first member
// The letters of each script, built on first use.
inline const RulesArray& GetRules()
{
    if (g_00000001425325C8 > _Init_thread_epoch)
    {
        crt::_Init_thread_header(&g_00000001425325C8);
        if (g_00000001425325C8 == -1)
        {
            new (&g_00000001425325B0) RulesArray({
                { "Latin", "\\u0041-\\u005a\\u0061-\\u007a\\u00c0-\\u00d6\\u00d8-\\u00f6\\u00f8-\\u017e\\u0180-\\u0188\\u0190-\\u0198\\u01c0-\\u0217", 3, 12, false },
                { "Cyrillic", "\\u0400-\\u04ff\\u0500-\\u052f", 3, 12, false },
                { "Korean", "\\uAC00-\\uD7AF", 2, 8, false },
                { "CJK", "\\u3400-\\u4DBF\\u4E00-\\u9FFF\\uF900-\\uFAFF", 2, 8, false },
                { "Thai", "\\u0E00-\\u0E7F", 2, 8, false },
                { "Japanese", "\\u3040-\\u309F\\u30A0-\\u30FF\\u31F0-\\u31FF\\uFF00-\\uFFEF\\u2F00-\\u2FDF\\u4E00-\\u9FD5\\uF900-\\uFAFF\\u2E80-\\u2EFF\\u31C0-\\u31EF\\u3400-\\u4DBF", 2, 8, false },
            });
            atexit(sub_000000014154C8D0);
            crt::_Init_thread_footer(&g_00000001425325C8);
        }
    }
    return g_00000001425325B0;
}

inline Matchers MakeMatchers(const RulesArray& tRules)
{
    Matchers aMatchers(tRules.nSize);
    Matcher* pOut = aMatchers.pData;
    for (const Rules* p = tRules.pData, *pEnd = p + tRules.nSize; p != pEnd; ++pOut, ++p)
    {
        Matcher tMatcher = sub_00000001412E4000(p);
        *pOut = (Matcher&&)tMatcher;
    }
    return aMatchers;
}

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const char g_00000001416459D0[];   // 0x00000001416459D0
struct NameCheck
{
    const void* pVtbl;                      // 0x00
    MatcherArray aMatchers;                 // 0x08

    __forceinline NameCheck(MatcherArray&& a) : pVtbl(g_000000014162B7F8), aMatchers((MatcherArray&&)a) { pVtbl = g_00000001416459D0; }
};
extern NameCheck g_0000000142532588;   // 0x0000000142532588
// iblis: differs the object is built here, the other unit only hands it on

// Makes the check of a name's letters and length, one matcher for each script.
// 0x00000001412E43D0
NameCheck* sub_00000001412E43D0()
{
    const Matchers aMatchers = MakeMatchers(GetRules());
    NameCheck* const pCheck = new (&g_0000000142532588) NameCheck(MatcherArray(aMatchers));
    return pCheck;
}
