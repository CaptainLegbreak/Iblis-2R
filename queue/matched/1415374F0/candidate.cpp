// Json::Value::operator[] const from the published source of JsonCpp 0.5.0 (src/lib_json/json_value.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its class is Json::Value; the names here are the ones the other units use.
// iblis: eh:sc

#include <cstring>
#include <map>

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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

// The game's operator new, inlined everywhere by link-time code generation.
inline void* __cdecl operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
inline void* __cdecl operator new[](size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
void __cdecl operator delete(void* pMemory) noexcept;   // 0x00000001405B4DA0
inline void __cdecl operator delete[](void* pMemory) noexcept { operator delete(pMemory); }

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

    const char* cstr_;                 // 0x00
    int index_;                        // 0x08
};

typedef std::map<CZString, JsonValue_14136C180> ObjectValues;
typedef unsigned int UInt;
#define JSON_ASSERT(condition)

class JsonValue_14136C180
{
public:
    ~JsonValue_14136C180();   // 0x00000001415369E0
    const JsonValue_14136C180& operator[](const char* key) const;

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

extern JsonValue_14136C180 g_0000000141EBE588;   // 0x0000000141EBE588
// iblis: differs JsonCpp 0.5.0 declares it with these types; the ABI is the same

// 0x00000001415374F0
const JsonValue_14136C180 & JsonValue_14136C180::operator[](const char *key) const
{
   JSON_ASSERT(type_ == nullValue  ||  type_ == objectValue);
   if (type_ == nullValue)
      return g_0000000141EBE588;
   CZString actualKey(key, CZString::noDuplication);
   ObjectValues::const_iterator it = value_.map_->find(actualKey);
   if (it == value_.map_->end())
      return g_0000000141EBE588;
   return (*it).second;
}
