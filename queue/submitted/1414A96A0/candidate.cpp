// std::map<Json::Value::CZString, Json::Value>::_Find_hint
// JsonCpp 0.5.0's own types, cut down to what is used here; the code is the C++ library's own (MSVC 14.28, <xtree>).
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc

#include <cstring>
#include <map>
#include <memory>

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

// 0x00000001414A96A0
template std::_Tree_find_hint_result<ObjectNode*> std::_Tree<ObjectTraits>::_Find_hint<CZString>(ObjectNode* const _Hint, const CZString& _Keyval) const;
