// Json::Reader::decodeDouble from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain. Its value class is Json::Value; the name here is the one the other units use.
// iblis: eh:sc

#include <string>
// The two parts of std::string that the game calls through shared copies.
template<> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x00000001407C3660
template<> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x00000001407C3A90

#include <stack>
#include <utility>
template<> std::string& std::string::append(const char* pText, size_t nLength);   // 0x0000000140BC1380
template<> std::string& std::string::insert(size_t nOffset, const char* pText, size_t nLength);   // 0x0000000141442930
extern "C" void* memcpy(void* pDest, const void* pSrc, size_t nSize);   // 0x00000001415714E0
int sub_00000001400A3C50(const char* szBuffer, const char* szFormat, ...);   // 0x00000001400A3C50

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

class JsonValue_14136C180
{
public:
    JsonValue_14136C180(double value) : type_(realValue), comments_(0) { value_.real_ = value; }
    JsonValue_14136C180(const JsonValue_14136C180& other);   // 0x0000000141536730
    ~JsonValue_14136C180();   // 0x00000001415369E0

    JsonValue_14136C180& operator=(const JsonValue_14136C180& other)
    {
        JsonValue_14136C180 temp(other);
        swap(temp);
        return *this;
    }
    void swap(JsonValue_14136C180& other)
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
    bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001415352B0
    bool decodeDouble(Token& token);
    JsonValue_14136C180& currentValue() { return *(nodes_.top()); }

    std::stack<JsonValue_14136C180*> nodes_;   // 0x00
};

// 0x0000000141534A50
bool Reader::decodeDouble(Token &token)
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
      count = sub_00000001400A3C50( buffer, "%lf", &value );
   }
   else
   {
      std::string buffer( token.start_, token.end_ );
      count = sub_00000001400A3C50( buffer.c_str(), "%lf", &value );
   }

   if ( count != 1 )
      return addError( "'" + std::string( token.start_, token.end_ ) + "' is not a number.", token );
   currentValue() = value;
   return true;
}
