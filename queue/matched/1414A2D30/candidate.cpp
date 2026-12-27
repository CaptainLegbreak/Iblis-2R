// Json::StyledWriter::writeArrayValue from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <string>
#include <vector>

// The two append members, each under a name of its own.
struct GameString : std::string
{
    GameString& AppendFill(size_t nCount, char cFill);   // 0x0000000140753620
};
// The list's append, under a name of its own because the string has a push_back too.
struct GameStringList : std::vector<std::string>
{
    void AppendText(const std::string& tValue);   // 0x00000001413BB270
};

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

typedef unsigned int UInt;

class JsonValue_1412DD920
{
public:
    UInt size() const noexcept;   // 0x00000001414A8850
    const JsonValue_1412DD920& operator[](UInt index) const;   // 0x00000001414A8B80
    ValueType type() const { return type_; }
    bool isArray() const { return type_ == nullValue || type_ == arrayValue; }
    bool isObject() const { return type_ == nullValue || type_ == objectValue; }

private:
    void* value_;              // 0x00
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
    void writeArrayValue(const JsonValue_1412DD920& value);

private:
    void writeValue(const JsonValue_1412DD920& value);                         // 0x00000001414A2780
    void writeCommentBeforeValue(const JsonValue_1412DD920& root);             // 0x00000001414A3150
    void writeCommentAfterValueOnSameLine(const JsonValue_1412DD920& root);    // 0x00000001414A32B0
    __forceinline void pushValue(const std::string& value);
    __forceinline void writeIndent();
    __forceinline void writeWithIndent(const std::string& value);
    void indent();   // 0x00000001414A30E0
    __forceinline void unindent();
    __forceinline bool isMultineArray(const JsonValue_1412DD920& value);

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

// The game's build writes every array over several lines: this test is a constant there. The single-line branch below is still
// the image's: the alignment of its loop is left before the epilogue (0x1414A3019).
bool StyledWriter_1414A3150::isMultineArray( const JsonValue_1412DD920 & )
{
   return true;
}

// 0x00000001414A2D30
void StyledWriter_1414A3150::writeArrayValue( const JsonValue_1412DD920 &value )
{
   unsigned size = value.size();
   if ( size == 0 )
      pushValue( "[]" );
   else
   {
      bool isArrayMultiLine = isMultineArray( value );
      if ( isArrayMultiLine )
      {
         writeWithIndent( "[" );
         indent();
         bool hasChildValue = !childValues_.empty();
         unsigned index =0;
         while ( true )
         {
            const JsonValue_1412DD920 &childValue = value[index];
            writeCommentBeforeValue( childValue );
            if ( hasChildValue )
               reinterpret_cast<Builder_1414A3050 *>( this )->Add( reinterpret_cast<const String_1414A3050 &>( childValues_[index] ) );
            else
            {
               writeIndent();
               writeValue( childValue );
            }
            if ( ++index == size )
            {
               writeCommentAfterValueOnSameLine( childValue );
               break;
            }
            document_ += ",";
            writeCommentAfterValueOnSameLine( childValue );
         }
         unindent();
         writeWithIndent( "]" );
      }
      else // output on a single line
      {
         document_ += "[ ";
         for ( unsigned index =0; index < size; ++index )
         {
            if ( index > 0 )
               document_ += ", ";
            document_ += childValues_[index];
         }
         document_ += " ]";
      }
   }
}
