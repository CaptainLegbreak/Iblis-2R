// iblis: std:c++17
#include <string>
#include <stdexcept>

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0

template <class T>
struct Allocator_141440B60
{
    typedef T value_type;

    Allocator_141440B60() {}
    template <class U> Allocator_141440B60(const Allocator_141440B60<U>&) {}
    T* allocate(size_t nCount);
    __forceinline void deallocate(T* pMemory, size_t nCount) { sub_0000000140752EC0(pMemory, nCount * sizeof(T)); }
};
template <class T, class U> bool operator==(const Allocator_141440B60<T>&, const Allocator_141440B60<U>&) { return true; }
template <class T, class U> bool operator!=(const Allocator_141440B60<T>&, const Allocator_141440B60<U>&) { return false; }

typedef std::basic_string<char, std::char_traits<char>, Allocator_141440B60<char> > Key_141440B60;

struct String_1412DD530;
struct StringVector_141440E60
{
    String_1412DD530* pFirst;
    String_1412DD530* pLast;
    String_1412DD530* pEnd;

    StringVector_141440E60() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    StringVector_141440E60(const StringVector_141440E60& tOther);   // 0x0000000141440E60
};

// A node of the global std::map<std::string, std::vector<std::string>> (0x141DCE7F0).
struct Node_141440B60
{
    Node_141440B60* pLeft;                  // 0x00
    Node_141440B60* pParent;                // 0x08
    Node_141440B60* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
    Key_141440B60 sKey;                     // 0x20
    StringVector_141440E60 tValue;          // 0x40
};

struct FindResult_141440B60
{
    Node_141440B60* pParent;
    int nChild;
    Node_141440B60* pBound;
};

struct Owner_141441130
{
    __declspec(noalias) FindResult_141440B60 FindLowerBound(const Key_141440B60& sKey);   // 0x0000000141441130
    // iblis: differs the real std::map lower bound: its key is the engine-allocator string, its result the _Tree_find_result
};

__forceinline bool Less_141440B60(const Key_141440B60& sLeft, const Key_141440B60& sRight)
{
    return sLeft.compare(sRight) < 0;
}

// 0x0000000141440B60
StringVector_141440E60 sub_0000000141440B60(Key_141440B60 sKey)
{
    Owner_141441130* pMap = nullptr;
    Node_141440B60* pBound = pMap->FindLowerBound(sKey).pBound;
    if (pBound->bIsNil || Less_141440B60(sKey, pBound->sKey))
        return StringVector_141440E60();
    pBound = pMap->FindLowerBound(sKey).pBound;
    if (pBound->bIsNil || Less_141440B60(sKey, pBound->sKey))
        std::_Xout_of_range("invalid map<K, T> key");
    return pBound->tValue;
}
