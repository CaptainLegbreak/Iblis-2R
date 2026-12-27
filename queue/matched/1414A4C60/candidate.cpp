// Json::Reader::readValue from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc
// iblis: std:c++17

#include <cstring>
#include <map>
#include <memory>
#include <stack>
#include <string>
#include <utility>

// `__declspec(noalias)` on the callees below that take a local by reference (addError, readToken, decodeString, decodeNumber)
// is non-original: in the game's whole-program build the compiler saw that none of them keeps the pointer, and let the
// tokens and messages share their stack slots.
// The parts of std::string that the game calls through shared copies.
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0
template <> __forceinline void std::allocator<char>::deallocate(char* const p, const size_t n) { sub_0000000140752EC0(p, n); }
template <> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x0000000140752A90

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

class CZString
{
public:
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

struct Handler_1414A7F20
{
    virtual void Slot00();
    virtual void* Duplicate(void* pValue);                       // 0x08
    virtual void Slot02();
    virtual char* DuplicateText(const char* pText, int nLength); // 0x18
    virtual void Release(char* pText);                           // 0x20
};

Handler_1414A7F20** sub_00000001414A7E10();   // 0x00000001414A7E10
// iblis: differs returns the address of the function-local static that holds the shared handler; the void() declaration came from a forwarder that ignores it
inline Handler_1414A7F20* valueAllocator() { return *sub_00000001414A7E10(); }

class JsonValue_1412DD920;
typedef std::map<CZString, JsonValue_1412DD920> ObjectValues;

enum CommentPlacement
{
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter
};

class JsonValue_1412DD920
{
public:
    JsonValue_1412DD920(ValueType type = nullValue) : type_(type), allocated_(0), comments_(0)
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
        }
    }
    JsonValue_1412DD920(const std::string& value) : type_(stringValue), allocated_(true), comments_(0)
    {
        value_.string_ = valueAllocator()->DuplicateText(value.c_str(), (unsigned int)value.length());
    }
    JsonValue_1412DD920(bool value) : type_(booleanValue), comments_(0) { value_.bool_ = value; }
    JsonValue_1412DD920(const JsonValue_1412DD920& other);   // 0x00000001414A80F0
    ~JsonValue_1412DD920();   // 0x00000001414A83A0

    // Forced inline: link-time code generation put it into every one of the four assignments below.
    __forceinline JsonValue_1412DD920& operator=(const JsonValue_1412DD920& other)
    {
        JsonValue_1412DD920 temp(other);
        swap(temp);
        return *this;
    }
    void swap(JsonValue_1412DD920& other)
    {
        ValueType temp = type_;
        type_ = other.type_;
        other.type_ = temp;
        std::swap(value_, other.value_);
        int temp2 = allocated_;
        allocated_ = other.allocated_;
        other.allocated_ = temp2;
    }
    void setComment(const std::string& comment, CommentPlacement placement);   // 0x00000001414A9190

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
    void* comments_;           // 0x10
};

// The reader's stack of open values: std::stack<Json::Value*>, an MSVC std::deque of pointers, two to a block.
enum TokenType
{
    tokenEndOfStream = 0,
    tokenObjectBegin,
    tokenObjectEnd,
    tokenArrayBegin,
    tokenArrayEnd,
    tokenString,
    tokenNumber,
    tokenTrue,
    tokenFalse,
    tokenNull,
    tokenArraySeparator,
    tokenMemberSeparator,
    tokenComment,
    tokenError
};

class Reader;

class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;
    class Token
    {
    public:
        int type_;             // 0x00
        Location start_;       // 0x08
        Location end_;         // 0x10
    };
    __declspec(noalias) bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001414A6C70
    __declspec(noalias) bool readToken(Token& token);   // 0x00000001414A51F0
    bool readValue();
    bool readArray();   // 0x00000001414A5CB0
    // iblis: differs called here with no argument setup; whole-program optimization dropped the unused argument
    __declspec(noalias) bool decodeNumber(Token& token);   // 0x00000001414A5FC0
    __declspec(noalias) bool decodeString(Token& token, std::string& decoded);   // 0x00000001414A6700
    bool readObject();   // 0x00000001414A57D0
    // iblis: differs called here with no argument setup; whole-program optimization dropped the unused argument
    bool decodeString( Token &token )
    {
       std::string decoded;
       if ( !decodeString( token, decoded ) )
          return false;
       currentValue() = decoded;
       return true;
    }
    void skipCommentTokens( Token &token )
    {
       if ( allowComments_ )
       {
          do
          {
             readToken( token );
          }
          while ( token.type_ == tokenComment );
       }
       else
       {
          readToken( token );
       }
    }

    JsonValue_1412DD920& currentValue() { return *(nodes_.top()); }

    std::stack<JsonValue_1412DD920*> nodes_;   // 0x00
    char unk0x28[0x28];        // the errors
    std::string document_;     // 0x50
    Location begin_;           // 0x70
    Location end_;             // 0x78
    Location current_;         // 0x80
    Location lastValueEnd_;    // 0x88
    JsonValue_1412DD920* lastValue_;   // 0x90
    std::string commentsBefore_;   // 0x98
    bool allowComments_;       // 0xB8, features_.allowComments_
    bool strictRoot_;          // 0xB9, features_.strictRoot_
    bool collectComments_;     // 0xBA
};

// 0x00000001414A4C60
bool Reader::readValue()
{
   Token token;
   skipCommentTokens( token );
   bool successful = true;

   if ( collectComments_  &&  !commentsBefore_.empty() )
   {
      currentValue().setComment( commentsBefore_, commentBefore );
      commentsBefore_ = "";
   }


   switch ( token.type_ )
   {
   case tokenObjectBegin:
      successful = readObject();
      break;
   case tokenArrayBegin:
      successful = readArray();
      break;
   case tokenNumber:
      successful = decodeNumber( token );
      break;
   case tokenString:
      successful = decodeString( token );
      break;
   case tokenTrue:
      currentValue() = true;
      break;
   case tokenFalse:
      currentValue() = false;
      break;
   case tokenNull:
      currentValue() = JsonValue_1412DD920();
      break;
   default:
      return addError( "Syntax error: value, object or array expected.", token );
   }

   if ( collectComments_ )
   {
      lastValueEnd_ = current_;
      lastValue_ = &currentValue();
   }

   return successful;
}
