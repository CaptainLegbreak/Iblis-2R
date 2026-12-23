// Json::Value::getMemberNames from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the names here are the ones the other units use.
// iblis: eh:sc

#include <cstring>
#include <map>
#include <string>
#include <vector>

struct String_14136BD90;
void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast) noexcept;   // 0x000000014136BD90

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x00000001407C3A90
template <> string& string::assign(const char* pText, size_t nCount);   // 0x00000001407C3660
template <> void vector<string>::_Reallocate_exactly(size_t nCapacity);   // 0x0000000141532DC0
template <> void vector<string>::push_back(string&& tValue);   // 0x000000014145A1E0
template <> __forceinline void _Destroy_range<allocator<string> >(string* pFirst, string* const pLast, allocator<string>&) noexcept
{
    sub_000000014136BD90(reinterpret_cast<String_14136BD90*>(pFirst), reinterpret_cast<String_14136BD90*>(pLast));
}
template <> void vector<string>::_Xlength();   // 0x00000001401B4B70
}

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

struct Handler_141536560
{
    virtual ~Handler_141536560();
    virtual char* makeMemberName(const char* memberName);                      // 0x08
    virtual void releaseMemberName(char* memberName);                          // 0x10
    virtual char* duplicateStringValue(const char* value, unsigned int length = 0xFFFFFFFF);   // 0x18
    virtual void releaseStringValue(char* value);                              // 0x20
};
Handler_141536560** sub_0000000141536450();   // 0x0000000141536450
// iblis: differs JsonCpp prototype; this unit spells the record types its own way
inline Handler_141536560* valueAllocator() { return *sub_0000000141536450(); }

class JsonValue_14136C180;

class CZString
{
public:
    enum DuplicationPolicy
    {
        noDuplication = 0,
        duplicate,
        duplicateOnCopy
    };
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

    const char* c_str() const { return cstr_; }

    const char* cstr_;                 // 0x00
    int index_;                        // 0x08
};

typedef std::map<CZString, JsonValue_14136C180> ObjectValues;
// The iterator's step stays out of line, as in the original.
template <> ObjectValues::const_iterator& ObjectValues::const_iterator::operator++() noexcept;   // 0x0000000141537930

#define JSON_ASSERT(condition)

class JsonValue_14136C180
{
public:
    typedef std::vector<std::string> Members;
    ~JsonValue_14136C180();   // 0x00000001415369E0
    Members getMemberNames() const;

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

// 0x0000000141537630
JsonValue_14136C180::Members JsonValue_14136C180::getMemberNames() const
{
   JSON_ASSERT( type_ == nullValue  ||  type_ == objectValue );
   if ( type_ == nullValue )
       return Members();
   Members members;
   members.reserve( value_.map_->size() );
   // non-original: the library has these two lines the other way round
   ObjectValues::const_iterator itEnd = value_.map_->end();
   ObjectValues::const_iterator it = value_.map_->begin();
   for ( ; it != itEnd; ++it )
      members.push_back( std::string( (*it).first.c_str() ) );
   return members;
}
