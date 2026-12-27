// std::map<Json::Value::CZString, Json::Value>::insert, with a hint
// JsonCpp 0.5.0's own types, cut down to what is used here; the code is the C++ library's own (MSVC 14.28, <xtree>).
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc
// iblis: std:c++17

#include <cstring>
#include <map>
#include <memory>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(size_t nSize, size_t nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The game's operator new, inlined everywhere by link-time code generation.
inline void* __cdecl operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void* __cdecl operator new[](size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
void __cdecl operator delete(void* pMemory) noexcept;   // 0x00000001405462D0
inline void __cdecl operator delete[](void* pMemory) noexcept { operator delete(pMemory); }

struct Handler_1414A7F20
{
    virtual ~Handler_1414A7F20();
    virtual char* makeMemberName(const char* memberName);                      // 0x08
    virtual void releaseMemberName(char* memberName);                          // 0x10
    virtual char* duplicateStringValue(const char* value, unsigned int length = 0xFFFFFFFF);   // 0x18
    virtual void releaseStringValue(char* value);                              // 0x20
};
Handler_1414A7F20** sub_00000001414A7E10();   // 0x00000001414A7E10
// iblis: differs JsonCpp prototype; this unit spells the record types its own way

class CZString
{
public:
    CZString(const CZString& other);   // 0x00000001414A7F20
    // 0x00000001414A7F90
    ~CZString()
    {
        if (cstr_ && index_ == 1)
            (*sub_00000001414A7E10())->releaseMemberName(const_cast<char*>(cstr_));
    }
    __forceinline bool operator<(const CZString& other) const
    {
        if (cstr_)
            return strcmp(cstr_, other.cstr_) < 0;
        return index_ < other.index_;
    }

private:
    const char* cstr_;                 // 0x00
    int index_;                        // 0x08
};

class JsonValue_1412DD920
{
public:
    JsonValue_1412DD920(const JsonValue_1412DD920& other);   // 0x00000001414A80F0
    ~JsonValue_1412DD920();   // 0x00000001414A83A0

private:
    long long value_;                  // 0x00
    int type_;                         // 0x08
    void* comments_;                   // 0x10
};

// The map's order. std::less written out with its comparison forced inline: the original has every comparison inlined.
template <>
struct std::less<CZString>
{
    __forceinline bool operator()(const CZString& left, const CZString& right) const
    {
        return left < right;
    }
};

typedef std::map<CZString, JsonValue_1412DD920> ObjectValues;
typedef std::_Tmap_traits<CZString, JsonValue_1412DD920, std::less<CZString>, std::allocator<std::pair<const CZString, JsonValue_1412DD920>>, false> ObjectTraits;
typedef std::_Tree_node<std::pair<const CZString, JsonValue_1412DD920>, void*> ObjectNode;

// The nodes come from the allocator that the game's operator new uses and go back through the library's own
// _Deallocate, which has an address of its own here.
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0

template <>
__forceinline void std::allocator<ObjectNode>::deallocate(ObjectNode* const pNode, const size_t nCount)
{
    sub_0000000140752EC0(pNode, sizeof(ObjectNode) * nCount);
}

template <>
__forceinline std::allocator<ObjectNode>& std::_Tree<ObjectTraits>::_Getal() noexcept
{
    return _Mypair._Myval2._Get_first();
}

// The original's state table shows that the search can't throw. The library doesn't say so; nothrow is non-original.
template <>
template <>
__declspec(nothrow) std::_Tree_find_hint_result<ObjectNode*> std::_Tree<ObjectTraits>::_Find_hint<CZString>(ObjectNode* const _Hint, const CZString& _Keyval) const;   // 0x00000001414A96A0

template <>
ObjectNode* std::_Tree_val<std::_Tree_simple_types<std::pair<const CZString, JsonValue_1412DD920>>>::_Insert_node(const std::_Tree_id<ObjectNode*> _Loc, ObjectNode* const _Newnode) noexcept;   // 0x0000000141309F00
// iblis: differs the library's own member, as this unit has it

namespace std
{
[[noreturn]] void _Xlength_error(const char* pMessage);   // 0x00000001414B8D88
[[noreturn]] void _Throw_tree_length_error();   // 0x0000000141307F90
}

typedef std::_Tree<ObjectTraits>::iterator ObjectIterator;
typedef std::_Tree<ObjectTraits>::const_iterator ObjectConstIterator;

// 0x00000001414A9360
template ObjectIterator std::_Tree<ObjectTraits>::insert(ObjectConstIterator _Where, const std::pair<const CZString, JsonValue_1412DD920>& _Val);
