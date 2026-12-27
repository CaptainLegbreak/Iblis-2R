// Json::Value::resolveReference (its isStatic argument is always false in the game, so link-time code
// generation folded it) from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the names here are the ones the other units use.
// iblis: eh:sc
// iblis: std:c++17

#include <cstring>
#include <map>
#include <memory>
#include <utility>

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

void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0

enum ValueType
{
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

enum CommentPlacement
{
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

#define JSON_ASSERT_UNREACHABLE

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
inline Handler_1414A7F20* valueAllocator() { return *sub_00000001414A7E10(); }

class JsonValue_1412DD920;

class CZString
{
public:
    enum DuplicationPolicy
    {
        noDuplication = 0,
        duplicate,
        duplicateOnCopy
    };
    // Written out so that the compiler sees, as the original did, that it keeps no pointer to its argument.
    // 0x00000001414A7F20
    __declspec(noinline) CZString(const CZString& other)
    {
        cstr_ = other.index_ && other.cstr_ ? valueAllocator()->makeMemberName(other.cstr_) : other.cstr_;
        index_ = other.cstr_ ? other.index_ != 0 : other.index_;
    }
    CZString(int index) : cstr_(0), index_(index) {}
    CZString(const char* cstr, DuplicationPolicy allocate)
        : cstr_(allocate == duplicate ? valueAllocator()->makeMemberName(cstr) : cstr), index_(allocate)
    {
    }
    ~CZString()
    {
        if (cstr_ && index_ == duplicate)
            valueAllocator()->releaseMemberName(const_cast<char*>(cstr_));
    }
    bool operator<(const CZString& other) const
    {
        if (cstr_)
            return strcmp(cstr_, other.cstr_) < 0;
        return index_ < other.index_;
    }
    bool operator==(const CZString& other) const
    {
        if (cstr_)
            return strcmp(cstr_, other.cstr_) == 0;
        return index_ == other.index_;
    }

    const char* cstr_;                 // 0x00
    int index_;                        // 0x08
};

typedef std::map<CZString, JsonValue_1412DD920> ObjectValues;
typedef unsigned int UInt;
#define JSON_ASSERT(condition)

class JsonValue_1412DD920
{
public:
    __forceinline JsonValue_1412DD920(ValueType type);
    JsonValue_1412DD920(const JsonValue_1412DD920& other);   // 0x00000001414A80F0
    ~JsonValue_1412DD920();   // 0x00000001414A83A0
    JsonValue_1412DD920& operator=(const JsonValue_1412DD920& other);
    void swap(JsonValue_1412DD920& other);
    JsonValue_1412DD920& resolveReference(const char* key);

private:
    union ValueHolder
    {
        int int_;
        unsigned int uint_;
        double real_;
        bool bool_;
        char* string_;
        ObjectValues* map_;
    } value_;                  // 0x00
    ValueType type_ : 8;       // 0x08
    int allocated_ : 1;
    void* comments_;    // 0x10
};

extern JsonValue_1412DD920 g_0000000141DCF2B0;   // 0x0000000141DCF2B0

typedef std::_Tmap_traits<CZString, JsonValue_1412DD920, std::less<CZString>, std::allocator<std::pair<const CZString, JsonValue_1412DD920>>, false> ObjectTraits;
typedef std::_Tree_node<std::pair<const CZString, JsonValue_1412DD920>, void*> ObjectNode;
typedef std::_Tree_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const CZString, JsonValue_1412DD920>>>> ObjectIterator;
typedef std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const CZString, JsonValue_1412DD920>>>> ObjectConstIterator;

template <>
ObjectIterator std::_Tree<ObjectTraits>::insert(ObjectConstIterator _Where, const std::pair<const CZString, JsonValue_1412DD920>& _Val);   // 0x00000001414A9360
// iblis: differs the library's own member, as this unit has it

template <>
__forceinline ObjectValues::map() : _Mybase(key_compare())
{
}

JsonValue_1412DD920::JsonValue_1412DD920(ValueType type) : type_(type) , allocated_(0) , comments_(0)
{
   switch (type)
   {
   case nullValue:
      break;
   case intValue:
   case uintValue:
      value_.int_ = 0;
      break;
   case realValue:
      value_.real_ = 0.0;
      break;
   case stringValue:
      value_.string_ = 0;
      break;
   case arrayValue:
   case objectValue:
      value_.map_ = new ObjectValues();
      break;
   case booleanValue:
      value_.bool_ = false;
      break;
   default:
      JSON_ASSERT_UNREACHABLE;
   }
}

inline void JsonValue_1412DD920::swap(JsonValue_1412DD920 &other)
{
   ValueType temp = type_;
   type_ = other.type_;
   other.type_ = temp;
   std::swap(value_, other.value_);
   int temp2 = allocated_;
   allocated_ = other.allocated_;
   other.allocated_ = temp2;
}

inline JsonValue_1412DD920 & JsonValue_1412DD920::operator=(const JsonValue_1412DD920 &other)
{
   JsonValue_1412DD920 temp(other);
   swap(temp);
   return *this;
}

// 0x00000001414A8C30
JsonValue_1412DD920 & JsonValue_1412DD920::resolveReference(const char *key)
{
   JSON_ASSERT(type_ == nullValue  ||  type_ == objectValue);
   if (type_ == nullValue)
      *this = JsonValue_1412DD920(objectValue);
   CZString actualKey(key, CZString::duplicateOnCopy);
   ObjectValues::iterator it = value_.map_->lower_bound(actualKey);
   if (it != value_.map_->end()  &&  (*it).first == actualKey)
      return (*it).second;

   const ObjectValues::value_type defaultValue(actualKey, g_0000000141DCF2B0);
   it = value_.map_->insert(it, defaultValue);
   JsonValue_1412DD920 &value = (*it).second;
   return value;
}
