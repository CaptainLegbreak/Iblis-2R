// Json::Reader::decodeDouble from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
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

int sub_0000000140093350(const char* szBuffer, const char* szFormat, ...);   // 0x0000000140093350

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
    JsonValue_1412DD920(double value) : type_(realValue), comments_(0) { value_.real_ = value; }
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
    bool decodeDouble(Token& token);
    JsonValue_1412DD920& currentValue() { return *(nodes_.top()); }

    std::stack<JsonValue_1412DD920*> nodes_;   // 0x00
};

// 0x00000001414A6410
bool Reader::decodeDouble( Token &token )
{
   double value = 0;
   const int bufferSize = 32;
   int count;
   int length = int(token.end_ - token.start_);
   if ( length <= bufferSize )
   {
      Char buffer[bufferSize];
      memcpy( buffer, token.start_, length );
      buffer[length] = 0;
      count = sub_0000000140093350( buffer, "%lf", &value );
   }
   else
   {
      std::string buffer( token.start_, token.end_ );
      count = sub_0000000140093350( buffer.c_str(), "%lf", &value );
   }

   if ( count != 1 )
      return addError( "'" + std::string( token.start_, token.end_ ) + "' is not a number.", token );
   currentValue() = value;
   return true;
}
