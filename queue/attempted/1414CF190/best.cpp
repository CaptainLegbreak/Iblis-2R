// iblis: std:c++17
#include <string>
#include <stdexcept>

void sub_00000001407C3A90(void* pMemory, unsigned long long nBytes);   // 0x00000001407C3A90

template <class T>
struct Allocator_1414CF190
{
    typedef T value_type;

    Allocator_1414CF190() {}
    template <class U> Allocator_1414CF190(const Allocator_1414CF190<U>&) {}
    T* allocate(size_t nCount);
    __forceinline void deallocate(T* pMemory, size_t nCount) { sub_00000001407C3A90(pMemory, nCount * sizeof(T)); }
};
template <class T, class U> bool operator==(const Allocator_1414CF190<T>&, const Allocator_1414CF190<U>&) { return true; }
template <class T, class U> bool operator!=(const Allocator_1414CF190<T>&, const Allocator_1414CF190<U>&) { return false; }

typedef std::basic_string<char, std::char_traits<char>, Allocator_1414CF190<char> > Key_1414CF190;

struct String_14136BD90;
struct StringVector_1414CF490
{
    String_14136BD90* pFirst;
    String_14136BD90* pLast;
    String_14136BD90* pEnd;

    StringVector_1414CF490() : pFirst(nullptr), pLast(nullptr), pEnd(nullptr) {}
    StringVector_1414CF490(const StringVector_1414CF490& tOther);   // 0x00000001414CF490
};

// A node of the global std::map<std::string, std::vector<std::string>> (0x141EBDAC8).
struct Node_1414CF190
{
    Node_1414CF190* pLeft;                  // 0x00
    Node_1414CF190* pParent;                // 0x08
    Node_1414CF190* pRight;                 // 0x10
    char nColor;                            // 0x18
    char bIsNil;                            // 0x19
    Key_1414CF190 sKey;                     // 0x20
    StringVector_1414CF490 tValue;          // 0x40
};

struct FindResult_1414CF190
{
    Node_1414CF190* pParent;
    int nChild;
    Node_1414CF190* pBound;
};

struct Owner_1414CF760
{
    __declspec(noalias) FindResult_1414CF190 FindLowerBound(const Key_1414CF190& sKey);   // 0x00000001414CF760
    // iblis: differs the real std::map lower bound: its key is the engine-allocator string, its result the _Tree_find_result
};

__forceinline bool Less_1414CF190(const Key_1414CF190& sLeft, const Key_1414CF190& sRight)
{
    return sLeft.compare(sRight) < 0;
}

// 0x00000001414CF190
StringVector_1414CF490 sub_00000001414CF190(Key_1414CF190 sKey)
{
    Owner_1414CF760* pMap = nullptr;
    Node_1414CF190* pBound = pMap->FindLowerBound(sKey).pBound;
    if (pBound->bIsNil || Less_1414CF190(sKey, pBound->sKey))
        return StringVector_1414CF490();
    pBound = pMap->FindLowerBound(sKey).pBound;
    if (pBound->bIsNil || Less_1414CF190(sKey, pBound->sKey))
        std::_Xout_of_range("invalid map<K, T> key");
    return pBound->tValue;
}
