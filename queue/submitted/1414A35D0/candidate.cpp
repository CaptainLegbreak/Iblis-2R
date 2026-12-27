// Json::StyledStreamWriter::writeValue from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledStreamWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <ostream>
#include <string>
#include <vector>

struct String_1412DD530;
void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast) noexcept;   // 0x00000001412DD530

// The fill form of append, under a name of its own.
struct GameString : std::string
{
    GameString& AppendFill(size_t nCount, char cFill);   // 0x0000000140753620
};

// The library's operators for a text and for a character stay out of line.
std::ostream& sub_00000001413B8920(std::ostream& tStream, const char* pText);   // 0x00000001413B8920
std::ostream& sub_00000001413C3FC0(std::ostream& tStream, char c);   // 0x00000001413C3FC0

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> string& string::assign(const char* pText, size_t nCount);   // 0x0000000140752A90
template <> string& string::append(const char* pText, size_t nCount);   // 0x0000000140B47040
template <> __forceinline string& string::append(size_t nCount, char cFill)
{
    return static_cast<GameString*>(this)->AppendFill(nCount, cFill);
}
template <> void vector<string>::push_back(const string& tValue);   // 0x00000001413BB270
template <> __forceinline void _Destroy_range<allocator<string> >(string* pFirst, string* const pLast, allocator<string>&) noexcept
{
    sub_00000001412DD530(reinterpret_cast<String_1412DD530*>(pFirst), reinterpret_cast<String_1412DD530*>(pLast));
}
template <> ostream& _Insert_string(ostream& tStream, const char* pText, size_t nCount);   // 0x00000001413B8C90
// non-original: these two are written out here because the original reads the size before the text and writes it after
// finding the text; the library functions have the same meaning.
template <> __forceinline void string::_Eos(size_t nNewSize)
{
    char* pText = _Mypair._Myval2._Myptr();
    _Mypair._Myval2._Mysize = nNewSize;
    pText[nNewSize] = 0;
}
template <> __forceinline ostream& operator<<(ostream& tStream, const string& tText)
{
    const size_t n = tText.size();
    return _Insert_string(tStream, tText.data(), n);
}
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

typedef int Int;
typedef unsigned int UInt;

// The formatting functions, valueToString three times, each under a name of its own.
std::string intToString( Int value );   // 0x00000001414A1EB0
// iblis: differs JsonCpp prototype; returns the string by value, as this caller uses it
std::string uintToString( UInt value );   // 0x00000001414A1F70
// iblis: differs JsonCpp prototype; returns the string by value, as this caller uses it
std::string doubleToString( double value );   // 0x00000001414A2010
std::string valueToQuotedString( const char *value );   // 0x00000001414A2170

inline std::string valueToString( bool value )
{
   return value ? "true" : "false";
}

class JsonValue_1412DD920
{
public:
    typedef std::vector<std::string> Members;

    ValueType type() const { return type_; }
    const char* asCString() const { return value_; }
    Int asInt() const;   // 0x00000001414A8520
    UInt asUInt() const;   // 0x00000001414A8620
    double asDouble() const;   // 0x00000001414A8720
    bool asBool() const;   // 0x00000001414A87D0
    // non-original: noalias, the link saw that the call keeps no pointer to the list it fills.
    __declspec(noalias) Members getMemberNames() const;   // 0x00000001414A8FF0
    const JsonValue_1412DD920& operator[](const char* key) const;   // 0x00000001414A8EB0
    const JsonValue_1412DD920& operator[](const std::string& key) const { return (*this)[ key.c_str() ]; }

private:
    const char* value_;        // 0x00
    ValueType type_ : 8;       // 0x08
    int allocated_ : 1;
    void* comments_;           // 0x10
};

class StyledStreamWriter_1414A3B70
{
public:
    void writeValue(const JsonValue_1412DD920& value);

private:
    void writeArrayValue(const JsonValue_1412DD920& value);                    // 0x00000001414A3B70
    void writeCommentBeforeValue(const JsonValue_1412DD920& root);             // 0x00000001414A4000
    void writeCommentAfterValueOnSameLine(const JsonValue_1412DD920& root);    // 0x00000001414A4170
    __forceinline void pushValue(const std::string& value);
    __forceinline void writeIndent();
    __forceinline void writeWithIndent(const std::string& value);
    __forceinline void indent();
    __forceinline void unindent();

    typedef std::vector<std::string> ChildValues;

    ChildValues childValues_;      // 0x00
    std::ostream* document_;       // 0x18
    std::string indentString_;     // 0x20
    int rightMargin_;              // 0x40
    std::string indentation_;      // 0x48
    bool addChildValues_;          // 0x68
};

void StyledStreamWriter_1414A3B70::pushValue( const std::string &value )
{
   if ( addChildValues_ )
      childValues_.push_back( value );
   else
      *document_ << value;
}

void StyledStreamWriter_1414A3B70::writeIndent()
{
   sub_00000001413C3FC0( *document_, '\n' ) << indentString_;
}

void StyledStreamWriter_1414A3B70::writeWithIndent( const std::string &value )
{
   writeIndent();
   *document_ << value;
}

void StyledStreamWriter_1414A3B70::indent()
{
   indentString_ += indentation_;
}

void StyledStreamWriter_1414A3B70::unindent()
{
   indentString_.resize( indentString_.size() - indentation_.size() );
}

// 0x00000001414A35D0
void StyledStreamWriter_1414A3B70::writeValue( const JsonValue_1412DD920 &value )
{
   switch ( value.type() )
   {
   case nullValue:
      pushValue( "null" );
      break;
   case intValue:
      pushValue( intToString( value.asInt() ) );
      break;
   case uintValue:
      pushValue( uintToString( value.asUInt() ) );
      break;
   case realValue:
      pushValue( doubleToString( value.asDouble() ) );
      break;
   case stringValue:
      pushValue( valueToQuotedString( value.asCString() ) );
      break;
   case booleanValue:
      pushValue( valueToString( value.asBool() ) );
      break;
   case arrayValue:
      writeArrayValue( value);
      break;
   case objectValue:
      {
         JsonValue_1412DD920::Members members( value.getMemberNames() );
         if ( members.empty() )
            pushValue( "{}" );
         else
         {
            writeWithIndent( "{" );
            indent();
            JsonValue_1412DD920::Members::iterator it = members.begin();
            while ( true )
            {
               const std::string &name = *it;
               const JsonValue_1412DD920 &childValue = value[name];
               writeCommentBeforeValue( childValue );
               writeWithIndent( valueToQuotedString( name.c_str() ) );
               sub_00000001413B8920( *document_, " : " );
               writeValue( childValue );
               if ( ++it == members.end() )
               {
                  writeCommentAfterValueOnSameLine( childValue );
                  break;
               }
               sub_00000001413B8920( *document_, "," );
               writeCommentAfterValueOnSameLine( childValue );
            }
            unindent();
            writeWithIndent( "}" );
         }
      }
      break;
   }
}
