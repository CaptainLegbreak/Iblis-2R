// Json::Reader::readArray from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc

#include <cstring>
#include <map>
#include <stack>
#include <string>

// The parts of std::string that the game calls through shared copies.
template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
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
void __cdecl operator delete(void* pMemory) noexcept;   // 0x00000001405462D0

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

class JsonValue_1412DD920
{
public:
    JsonValue_1412DD920(ValueType type) : type_(type), allocated_(0), comments_(nullptr)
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
    JsonValue_1412DD920(const JsonValue_1412DD920& other);   // 0x00000001414A80F0
    ~JsonValue_1412DD920();   // 0x00000001414A83A0

    JsonValue_1412DD920& operator=(const JsonValue_1412DD920& other)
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
        ValueHolder tHeld = value_;
        value_ = other.value_;
        other.value_ = tHeld;
        int temp2 = allocated_;
        allocated_ = other.allocated_;
        other.allocated_ = temp2;
    }
    JsonValue_1412DD920& operator[](unsigned int index);   // 0x00000001414A88D0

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

// The reader's stack of open values: std::stack<Json::Value*>, whose push is the shared copy of std::deque's push_back.
struct NodeStack : std::stack<JsonValue_1412DD920*>
{
    void PushBack(JsonValue_1412DD920* const& pValue);   // 0x00000001414A7720
    // iblis: differs the library's own container, as this unit has it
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
bool sub_00000001414A6E00(Reader* pReader, int nStop);   // 0x00000001414A6E00

class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;
    class Token
    {
    public:
        TokenType type_;       // 0x00
        Location start_;       // 0x08
        Location end_;         // 0x10
    };
    bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001414A6C70
    bool readToken(Token& token);   // 0x00000001414A51F0
    bool readValue();   // 0x00000001414A4C60
    void skipSpaces()
    {
       while ( current_ != end_ )
       {
          Char c = *current_;
          if ( c == ' '  ||  c == '\t'  ||  c == '\r'  ||  c == '\n' )
             ++current_;
          else
             break;
       }
    }
    bool addErrorAndRecover( const std::string &message, Token &token, TokenType skipUntilToken )
    {
       addError( message, token );
       return sub_00000001414A6E00( this, skipUntilToken );
    }
    bool readArray(Token& token);

    JsonValue_1412DD920& currentValue() { return *(nodes_.top()); }

    NodeStack nodes_;   // 0x00
    char unk0x28[0x48];        // the errors and the document's text
    Location begin_, end_;             // 0x78
    Location current_;         // 0x80
};

// 0x00000001414A5CB0
bool Reader::readArray( Token &tokenStart )
{
   currentValue() = JsonValue_1412DD920( arrayValue );
   skipSpaces();
   if ( *current_ == ']' ) // empty array
   {
      Token endArray;
      readToken( endArray );
      return true;
   }
   int index = 0;
   while ( true )
   {
      JsonValue_1412DD920 &value = currentValue()[ index++ ];
      nodes_.PushBack( &value );
      bool ok = readValue();
      nodes_.pop();
      if ( !ok ) // error already set
         return sub_00000001414A6E00( this, tokenArrayEnd );

      Token token;
      // Accept Comment after last item in the array.
      ok = readToken( token );
      while ( token.type_ == tokenComment  &&  ok )
      {
         ok = readToken( token );
      }
      bool badTokenType = ( token.type_ == tokenArraySeparator  &&
                            token.type_ == tokenArrayEnd );
      if ( !ok  ||  badTokenType )
      {
         return addErrorAndRecover( "Missing ',' or ']' in array declaration",
                                    token,
                                    tokenArrayEnd );
      }
      if ( token.type_ == tokenArrayEnd )
         break;
   }
   return true;
}
