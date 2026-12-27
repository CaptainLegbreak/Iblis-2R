// Json::StyledWriter::writeValue from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <string>
#include <vector>

// The fill form of append, under a name of its own.
struct GameString : std::string
{
    GameString& AppendFill(size_t nCount, char cFill);   // 0x0000000140753620
};
// The list's append, under a name of its own because the string has a push_back too.
struct GameStringList : std::vector<std::string>
{
    void AppendText(const std::string& tValue);   // 0x00000001413BB270
};

struct String_1412DD530;
void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast) noexcept;   // 0x00000001412DD530

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> string& string::assign(const char* pText, size_t nCount);   // 0x0000000140752A90
template <> string& string::append(const char* pText, size_t nCount);   // 0x0000000140B47040
template <> __forceinline string& string::append(size_t nCount, char cFill)
{
    return static_cast<GameString*>(this)->AppendFill(nCount, cFill);
}
template <> void string::push_back(char c);   // 0x0000000140753900
template <> __forceinline void vector<string>::push_back(const string& tValue)
{
    static_cast<GameStringList*>(this)->AppendText(tValue);
}
template <> __forceinline void _Destroy_range<allocator<string> >(string* pFirst, string* const pLast, allocator<string>&) noexcept
{
    sub_00000001412DD530(reinterpret_cast<String_1412DD530*>(pFirst), reinterpret_cast<String_1412DD530*>(pLast));
}
// non-original: written out here because the image finds the text before it writes the size; the library function has the
// same meaning.
template <> __forceinline void string::_Eos(size_t nNewSize)
{
    char* pText = _Mypair._Myval2._Myptr();
    _Mypair._Myval2._Mysize = nNewSize;
    pText[nNewSize] = 0;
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

// writeWithIndent again, where the compiler left it out of line; the name is the one the other units use.
struct String_1414A3050;
struct Builder_1414A3050
{
    void Add(const String_1414A3050& tPart);   // 0x00000001414A3050
};

class StyledWriter_1414A3150
{
public:
    void writeValue(const JsonValue_1412DD920& value);

private:
    void writeArrayValue(const JsonValue_1412DD920& value);                    // 0x00000001414A2D30
    void writeCommentBeforeValue(const JsonValue_1412DD920& root);             // 0x00000001414A3150
    void writeCommentAfterValueOnSameLine(const JsonValue_1412DD920& root);    // 0x00000001414A32B0
    __forceinline void pushValue(const std::string& value);
    __forceinline void writeIndent();
    __forceinline void writeWithIndent(const std::string& value);
    void indent();   // 0x00000001414A30E0
    __forceinline void unindent();

    typedef std::vector<std::string> ChildValues;

    void* vfptr_;                  // 0x00
    ChildValues childValues_;      // 0x08
    std::string document_;         // 0x20
    std::string indentString_;     // 0x40
    int rightMargin_;              // 0x60
    int indentSize_;               // 0x64
    bool addChildValues_;          // 0x68
};

void StyledWriter_1414A3150::pushValue( const std::string &value )
{
   if ( addChildValues_ )
      childValues_.push_back( value );
   else
      document_ += value;
}

void StyledWriter_1414A3150::writeIndent()
{
   if ( document_.length() != 0 )
   {
      char last = *(document_.data()+document_.length()-1);
      if ( last == ' ' )     // already indented
         return;
      if ( last != '\n' )    // Comments may add new-line
         document_ += '\n';
   }
   document_ += indentString_;
}

void StyledWriter_1414A3150::writeWithIndent( const std::string &value )
{
   writeIndent();
   document_ += value;
}

void StyledWriter_1414A3150::unindent()
{
   indentString_.resize( indentString_.size() - indentSize_ );
}

// 0x00000001414A2780
void StyledWriter_1414A3150::writeValue( const JsonValue_1412DD920 &value )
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
               reinterpret_cast<Builder_1414A3050 *>( this )->Add( reinterpret_cast<const String_1414A3050 &>( static_cast<const std::string &>( valueToQuotedString( name.c_str() ) ) ) );
               document_ += ": ";   // the game's text; the published one has a space before the colon too
               writeValue( childValue );
               if ( ++it == members.end() )
               {
                  writeCommentAfterValueOnSameLine( childValue );
                  break;
               }
               document_ += ",";
               writeCommentAfterValueOnSameLine( childValue );
            }
            unindent();
            writeWithIndent( "}" );
         }
      }
      break;
   }
}
