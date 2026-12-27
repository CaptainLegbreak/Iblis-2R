// std::map<Json::Value::CZString, Json::Value>::_Copy_nodes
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

class CZString
{
public:
    CZString(const CZString& other);   // 0x00000001414A7F20
    ~CZString();   // 0x00000001414A7F90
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

struct Node_1414A9490;
void sub_00000001414A9490(void* pTree, void* pAllocator, Node_1414A9490* pNode) noexcept;   // 0x00000001414A9490

// _Getal once more, for the copy's catch block, where the original calls it. Its body is here as in its own unit, so
// that the compiler sees which registers it leaves alone.
// 0x00000001402DCFB0
static __declspec(noinline) void* sub_00000001402DCFB0(void* pValue)
{
    return pValue;
}

template <>
template <>
__forceinline void std::_Tree_val<std::_Tree_simple_types<std::pair<const CZString, JsonValue_1412DD920>>>::_Erase_tree_and_orphan<std::allocator<ObjectNode>>(std::allocator<ObjectNode>&, ObjectNode* _Rootnode) noexcept
{
    sub_00000001414A9490(this, sub_00000001402DCFB0(this), reinterpret_cast<Node_1414A9490*>(_Rootnode));
}

// 0x00000001414A9570
template ObjectNode* std::_Tree<ObjectTraits>::_Copy_nodes(ObjectNode* _Rootnode, ObjectNode* _Wherenode, std::_Tree<ObjectTraits>::_Copy_tag _Movefl);
