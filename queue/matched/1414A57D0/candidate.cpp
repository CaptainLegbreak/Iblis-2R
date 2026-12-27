// Json::Reader::readObject from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc

#include <cstring>
#include <map>
#include <stack>
#include <string>
#include <utility>

// `__declspec(noalias)` on the four callees below that take a local by reference (assign, addError, readToken, decodeString)
// is non-original: in the game's whole-program build the compiler saw that none of them keeps the pointer, and let the
// tokens and messages share their stack slots.
// The parts of std::string that the game calls through shared copies.
template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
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

class JsonValue_1412DD920
{
public:
    JsonValue_1412DD920(ValueType type) : type_(type), allocated_(0), comments_(0)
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
        std::swap(value_, other.value_);
        int temp2 = allocated_;
        allocated_ = other.allocated_;
        other.allocated_ = temp2;
    }
    JsonValue_1412DD920& operator[](const char* key);   // 0x00000001414A8C30
    JsonValue_1412DD920& operator[](const std::string& key) { return (*this)[key.c_str()]; }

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

void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30

// The reader's stack of open values: std::stack<Json::Value*>, an MSVC std::deque of pointers, two to a block.
struct NodeStack : std::stack<JsonValue_1412DD920*>
{
    struct Data
    {
        void* unk00;                            // 0x00
        JsonValue_1412DD920*** ppMap;           // 0x08
        size_t nMapSize;                        // 0x10
        size_t nOffset;                         // 0x18
        size_t nSize;                           // 0x20
    };

    void GrowMap(size_t nCount);   // 0x00000001414A7950
    // std::deque's push_back.
    void push(JsonValue_1412DD920* const& pValue)
    {
        Data& tData = reinterpret_cast<Data&>(*this);
        if ((tData.nOffset + tData.nSize) % 2 == 0 && tData.nMapSize <= (tData.nSize + 2) / 2)
            GrowMap(1);
        const size_t nMask = tData.nMapSize * 2 - 1;
        tData.nOffset &= nMask;
        size_t nNewOffset = tData.nOffset + tData.nSize;
        size_t nBlock = (nNewOffset / 2) & (tData.nMapSize - 1);
        if (tData.ppMap[nBlock] == nullptr)
            tData.ppMap[nBlock] = static_cast<JsonValue_1412DD920**>(sub_0000000140752F30(2 * sizeof(pValue)));
        tData.ppMap[nBlock][nNewOffset % 2] = pValue;
        ++tData.nSize;
    }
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
        int type_;             // 0x00
        Location start_;       // 0x08
        Location end_;         // 0x10
    };
    __declspec(noalias) bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001414A6C70
    __declspec(noalias) bool readToken(Token& token);   // 0x00000001414A51F0
    bool readValue();   // 0x00000001414A4C60
    bool addErrorAndRecover( const std::string &message, Token &token, TokenType skipUntilToken )
    {
       addError( message, token );
       return sub_00000001414A6E00( this, skipUntilToken );
    }
    __declspec(noalias) bool decodeString(Token& token, std::string& decoded);   // 0x00000001414A6700
    bool readObject(Token& token);

    JsonValue_1412DD920& currentValue() { return *(nodes_.top()); }

    NodeStack nodes_;   // 0x00
    char unk0x28[0x48];        // the errors and the document's text
    Location begin_;           // 0x70
    Location end_;             // 0x78
    Location current_;         // 0x80
};

// 0x00000001414A57D0
bool Reader::readObject( Token &tokenStart )
{
   Token tokenName;
   std::string name;
   currentValue() = JsonValue_1412DD920( objectValue );
   while ( readToken( tokenName ) )
   {
      bool initialTokenOk = true;
      while ( tokenName.type_ == tokenComment  &&  initialTokenOk )
         initialTokenOk = readToken( tokenName );
      if  ( !initialTokenOk )
         break;
      if ( tokenName.type_ == tokenObjectEnd  &&  name.empty() )  // empty object
         return true;
      if ( tokenName.type_ != tokenString )
         break;

      name = "";
      if ( !decodeString( tokenName, name ) )
         return sub_00000001414A6E00( this, tokenObjectEnd );

      Token colon;
      if ( !readToken( colon ) ||  colon.type_ != tokenMemberSeparator )
      {
         return addErrorAndRecover( "Missing ':' after object member name",
                                    colon,
                                    tokenObjectEnd );
      }
      JsonValue_1412DD920 &value = currentValue()[ name ];
      nodes_.push( &value );
      bool ok = readValue();
      nodes_.pop();
      if ( !ok ) // error already set
         return sub_00000001414A6E00( this, tokenObjectEnd );

      Token comma;
      if ( !readToken( comma )
            ||  ( comma.type_ != tokenObjectEnd  &&
                  comma.type_ != tokenArraySeparator &&
                  comma.type_ != tokenComment ) )
      {
         return addErrorAndRecover( "Missing ',' or '}' in object declaration",
                                    comma,
                                    tokenObjectEnd );
      }
      bool finalizeTokenOk = true;
      while ( comma.type_ == tokenComment &&
              finalizeTokenOk )
         finalizeTokenOk = readToken( comma );
      if ( comma.type_ == tokenObjectEnd )
         return true;
   }
   return addErrorAndRecover( "Missing '}' or object member name",
                              tokenName,
                              tokenObjectEnd );
}
