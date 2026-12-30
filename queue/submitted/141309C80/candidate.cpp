// iblis: std:c++17
// std::map<text, int>::try_emplace(const text&), from the standard library's own header.
#define _Throw_tree_length_error sub_0000000141307F90
extern "C" int __cdecl memcmp(const void*, const void*, unsigned long long);   // 0x00000001414E2DA0
#include <map>
namespace std
{
[[noreturn]] void __cdecl _Xlength_error(const char* pText);   // 0x00000001414B8D88
}

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

template <class T> struct Alloc
{
    typedef T value_type;
    Alloc() {}
    template <class U> Alloc(const Alloc<U>&) {}
    T* allocate(size_t n) { return static_cast<T*>(GetAllocator()->Allocate(n * sizeof(T), 16)); }
    void deallocate(T* p, size_t);
    bool operator==(const Alloc&) const { return true; }
    bool operator!=(const Alloc&) const { return false; }
};
struct Text_141309C80
{
    union
    {
        char aBuffer[16];                   // 0x00
        char* pText;                        // 0x00
    };
    unsigned long long nSize;               // 0x10
    unsigned long long nCapacity;           // 0x18

    Text_141309C80(const Text_141309C80& t);   // 0x0000000140B46FA0
    ~Text_141309C80();
    const char* c_str() const
    {
        const char* p = aBuffer;
        if (nCapacity >= 16)
            p = pText;
        return p;
    }
    int Compare(const Text_141309C80& t) const
    {
        return Compare(c_str(), nSize, t.c_str(), t.nSize);
    }
    static int Compare(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
    {
        const int nResult = memcmp(pA, pB, nB < nA ? nB : nA);
        if (nResult != 0)
            return nResult;
        if (nA < nB)
            return -1;
        if (nA > nB)
            return 1;
        return 0;
    }
};
inline bool operator<(const Text_141309C80& a, const Text_141309C80& b) { return a.Compare(b) < 0; }
typedef Text_141309C80 Text;
struct LessText { __forceinline bool operator()(const Text& a, const Text& b) const { return a.Compare(b) < 0; } };
typedef std::map<Text, int, LessText, Alloc<std::pair<const Text, int>>> Map;
typedef std::_Tree_simple_types<std::pair<const Text, int>> Types;
template <> std::_Tree_val<Types>::_Nodeptr std::_Tree_val<Types>::_Insert_node(const std::_Tree_id<std::_Tree_val<Types>::_Nodeptr> _Loc, const std::_Tree_val<Types>::_Nodeptr _Newnode) noexcept;   // 0x0000000141309F00
// iblis: differs the standard library's own name for it

// 0x0000000141309C80
template std::pair<Types::_Nodeptr, bool> Map::_Try_emplace<const Text&>(const Text&);
