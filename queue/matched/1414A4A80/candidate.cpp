// Json::Reader::parse from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc
// iblis: std:c++17

#include <cstring>
#include <map>
#include <stack>
#include <string>
#include <utility>

// `__declspec(noalias)` on the four callees below that take a local by reference
// is non-original: in the game's whole-program build the compiler saw that none of them keeps the pointer, and let the
// tokens and messages share their stack slots.
// The parts of std::string that the game calls through shared copies.
void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes) noexcept;   // 0x0000000140752EC0
template <> __forceinline void std::allocator<char>::deallocate(char* const p, const size_t n) { sub_0000000140752EC0(p, n); }
template <> __declspec(noalias) std::string& std::string::assign(const char* pText, size_t nLength);   // 0x0000000140752A90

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
    bool isArray() const { return type_ == nullValue || type_ == arrayValue; }
    bool isObject() const { return type_ == nullValue || type_ == objectValue; }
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
// The reader's list of errors: std::deque<Json::Reader::ErrorInfo>.
struct Deque_1412DD230
{
    char aData[0x28];
};
void sub_00000001412DD230(Deque_1412DD230* pDeque);   // 0x00000001412DD230

// The reader's stack of open values: std::stack<Json::Value*>, whose push is out of line here.
struct NodeStack : std::stack<JsonValue_1412DD920*>
{
    void PushBack(JsonValue_1412DD920* const& pValue);   // 0x00000001414A7720
    // iblis: differs the library's own container, as this unit has it
    void push(JsonValue_1412DD920* const& pValue) { PushBack(pValue); }
};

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
    bool readValue();   // 0x00000001414A4C60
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

    // The published overload parse(beginDoc, endDoc, root, collectComments); inlined, so it has a name of its own here.
    bool parseRange( const char *beginDoc, const char *endDoc, 
                JsonValue_1412DD920 &root,
                bool collectComments )
    {
       if ( !allowComments_ )
       {
          collectComments = false;
       }

       begin_ = beginDoc;
       end_ = endDoc;
       collectComments_ = collectComments;
       current_ = begin_;
       lastValueEnd_ = 0;
       lastValue_ = 0;
       commentsBefore_ = "";
       sub_00000001412DD230( &errors_ );
       while ( !nodes_.empty() )
          nodes_.pop();
       nodes_.push( &root );
   
       bool successful = readValue();
       Token token;
       skipCommentTokens( token );
       if ( collectComments_  &&  !commentsBefore_.empty() )
          root.setComment( commentsBefore_, commentAfter );
       if ( strictRoot_ )
       {
          if ( !root.isArray()  &&  !root.isObject() )
          {
             // Set error location to start of doc, ideally should be first token found in doc
             token.type_ = tokenError;
             token.start_ = beginDoc;
             token.end_ = endDoc;
             addError( "A valid JSON document must be either an array or an object value.",
                       token );
             return false;
          }
       }
       return successful;
    }
    bool parse( const std::string &document, JsonValue_1412DD920 &root, bool collectComments );

    NodeStack nodes_;   // 0x00
    Deque_1412DD230 errors_;   // 0x28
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

// Reader::parse(document, root, collectComments), with the overload for a pointer range inlined.
// 0x00000001414A4A80
bool Reader::parse( const std::string &document, 
               JsonValue_1412DD920 &root,
               bool /*collectComments*/ )
{
   // Whole-program optimization: every caller passes the default, true.
   document_ = document;
   const char *begin = document_.c_str();
   const char *end = begin + document_.length();
   return parseRange( begin, end, root, true );
}
