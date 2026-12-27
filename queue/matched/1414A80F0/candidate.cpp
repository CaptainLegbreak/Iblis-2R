// Json::Value::Value(const Value&) from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the names here are the ones the other units use.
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
void __cdecl operator delete[](void* pMemory) noexcept;   // 0x00000001405462D0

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

class CZString
{
public:
    enum DuplicationPolicy
    {
        noDuplication = 0,
        duplicate,
        duplicateOnCopy
    };
    CZString(const CZString& other);   // 0x00000001414A7F20
    ~CZString();   // 0x00000001414A7F90
    bool operator<(const CZString& other) const
    {
        if (cstr_)
            return strcmp(cstr_, other.cstr_) < 0;
        return index_ < other.index_;
    }

    const char* cstr_;                 // 0x00
    int index_;                        // 0x08
};

class JsonValue_1414A80F0;
typedef std::map<CZString, JsonValue_1414A80F0> ObjectValues;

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

struct Comment_1414A7EA0;
void sub_00000001414A7EA0(Comment_1414A7EA0* pThis, const char* pText);   // 0x00000001414A7EA0

struct Comment_1414A7EA0
{
    char* pText;                    // 0x00

    Comment_1414A7EA0();   // 0x0000000140772850
    ~Comment_1414A7EA0();   // 0x00000001414A7E70
    void setComment(const char* text) { sub_00000001414A7EA0(this, text); }
};
typedef Comment_1414A7EA0 CommentInfo;

class JsonValue_1414A80F0
{
public:
    JsonValue_1414A80F0(const JsonValue_1414A80F0& other);
    ~JsonValue_1414A80F0();   // 0x00000001414A83A0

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
    CommentInfo* comments_;    // 0x10
};

typedef std::_Tmap_traits<CZString, JsonValue_1414A80F0, std::less<CZString>, std::allocator<std::pair<const CZString, JsonValue_1414A80F0>>, false> ObjectTraits;
typedef std::_Tree_node<std::pair<const CZString, JsonValue_1414A80F0>, void*> ObjectNode;

template <>
__forceinline void std::_Default_allocator_traits<std::allocator<ObjectNode>>::deallocate(std::allocator<ObjectNode>&, ObjectNode* const pNode, const size_t nCount)
{
    sub_0000000140752EC0(pNode, sizeof(ObjectNode) * nCount);
}

template <>
template <>
ObjectNode* std::_Tree<ObjectTraits>::_Copy_nodes(ObjectNode* _Rootnode, ObjectNode* _Wherenode, std::_Tree<ObjectTraits>::_Copy_tag _Movefl);   // 0x00000001414A9570
// iblis: differs the library's own member, as this unit has it

template <>
template <>
void std::_Tree_val<std::_Tree_simple_types<std::pair<const CZString, JsonValue_1414A80F0>>>::_Erase_tree(std::allocator<ObjectNode>& _Al, ObjectNode* _Rootnode) noexcept;   // 0x00000001414A9490
// iblis: differs the library's own member, as this unit has it

// 0x00000001414A80F0
JsonValue_1414A80F0::JsonValue_1414A80F0(const JsonValue_1414A80F0 &other) : type_(other.type_) , comments_(0)
{
   switch (type_)
   {
   case nullValue:
   case intValue:
   case uintValue:
   case realValue:
   case booleanValue:
      value_ = other.value_;
      break;
   case stringValue:
      if (other.value_.string_)
      {
         value_.string_ = valueAllocator()->duplicateStringValue(other.value_.string_);
         allocated_ = true;
      }
      else
         value_.string_ = 0;
      break;
   case arrayValue:
   case objectValue:
      value_.map_ = new ObjectValues(*other.value_.map_);
      break;
   default:
      JSON_ASSERT_UNREACHABLE;
   }
   if (other.comments_)
   {
      comments_ = new CommentInfo[numberOfCommentPlacement];
      for (int comment =0; comment < numberOfCommentPlacement; ++comment)
      {
         const CommentInfo &otherComment = other.comments_[comment];
         if (otherComment.pText)
            comments_[comment].setComment(otherComment.pText);
      }
   }
}
