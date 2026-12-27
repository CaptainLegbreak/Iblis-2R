// Json::Reader::decodeNumber from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its classes cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc

#include <cstring>
#include <stack>
#include <string>
#include <utility>

// The parts of std::string that the game calls through shared copies.
template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x0000000140752A90
template <> std::string& std::string::append(const char* pText, size_t nLength);   // 0x0000000140B47040
template <> std::string& std::string::insert(size_t nOffset, const char* pText, size_t nLength);   // 0x00000001413B42F0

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

class JsonValue_1412DD920
{
public:
    JsonValue_1412DD920(int value) : type_(intValue), comments_(0) { value_.int_ = value; }
    JsonValue_1412DD920(unsigned int value) : type_(uintValue), comments_(0) { value_.uint_ = value; }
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

private:
    union ValueHolder
    {
        int int_;
        unsigned int uint_;
        double real_;
        bool bool_;
        char* string_;
        void* map_;
    } value_;                  // 0x00
    ValueType type_ : 8;       // 0x08
    int allocated_ : 1;
    void* comments_;           // 0x10
};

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
    bool decodeDouble(Token& token);   // 0x00000001414A6410
    bool decodeNumber(Token& token);
    JsonValue_1412DD920& currentValue() { return *(nodes_.top()); }

    std::stack<JsonValue_1412DD920*> nodes_;   // 0x00
};

static const int minInt = int( ~((unsigned int)(-1)/2) );
static const int maxInt = int( (unsigned int)(-1)/2 );
static const unsigned int maxUInt = (unsigned int)(-1);

inline bool
in( Reader::Char c, Reader::Char c1, Reader::Char c2, Reader::Char c3, Reader::Char c4 )
{
   return c == c1  ||  c == c2  ||  c == c3  ||  c == c4;
}

// 0x00000001414A5FC0
bool Reader::decodeNumber( Token &token )
{
   bool isDouble = false;
   for ( Location inspect = token.start_; inspect != token.end_; ++inspect )
   {
      isDouble = isDouble
                 ||  in( *inspect, '.', 'e', 'E', '+' )
                 ||  ( *inspect == '-'  &&  inspect != token.start_ );
   }
   if ( isDouble )
      return decodeDouble( token );
   Location current = token.start_;
   bool isNegative = *current == '-';
   if ( isNegative )
      ++current;
   unsigned int threshold = (!isNegative ? maxUInt
                                        : (unsigned int)(-minInt)) / 10;
   unsigned int value = 0;
   while ( current < token.end_ )
   {
      Char c = *current++;
      if ( c < '0'  ||  c > '9' )
         return addError( "'" + std::string( token.start_, token.end_ ) + "' is not a number.", token );
      if ( value >= threshold )
         return decodeDouble( token );
      value = value * 10 + (unsigned int)(c - '0');
   }
   if ( isNegative )
      currentValue() = -int( value );
   else if ( value <= (unsigned int)(maxInt) )
      currentValue() = int( value );
   else
      currentValue() = value;
   return true;
}
