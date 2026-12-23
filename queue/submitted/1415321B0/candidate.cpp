// Json::StyledStreamWriter::writeArrayValue from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledStreamWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <ostream>
#include <string>
#include <vector>

struct String_14136BD90;
void sub_000000014136BD90(String_14136BD90* pFirst, String_14136BD90* pLast) noexcept;   // 0x000000014136BD90

// The two append members, each under a name of its own.
struct GameString : std::string
{
    GameString& AppendFill(size_t nCount, char cFill);   // 0x00000001407C41F0
};

// The library's operators for a text and for a character stay out of line.
std::ostream& sub_0000000141446F60(std::ostream& tStream, const char* pText);   // 0x0000000141446F60
std::ostream& sub_0000000141452600(std::ostream& tStream, char c);   // 0x0000000141452600

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x00000001407C3A90
template <> string& string::assign(const char* pText, size_t nCount);   // 0x00000001407C3660
template <> string& string::append(const char* pText, size_t nCount);   // 0x0000000140BC1380
template <> __forceinline string& string::append(size_t nCount, char cFill)
{
    return static_cast<GameString*>(this)->AppendFill(nCount, cFill);
}
template <> void vector<string>::_Reallocate_exactly(size_t nCapacity);   // 0x0000000141532DC0
template <> void vector<string>::push_back(const string& tValue);   // 0x00000001414498B0
template <> void vector<string>::_Xlength();   // 0x00000001401B4B70
template <> __forceinline void _Destroy_range<allocator<string> >(string* pFirst, string* const pLast, allocator<string>&) noexcept
{
    sub_000000014136BD90(reinterpret_cast<String_14136BD90*>(pFirst), reinterpret_cast<String_14136BD90*>(pLast));
}
template <> ostream& _Insert_string(ostream& tStream, const char* pText, size_t nCount);   // 0x00000001414472D0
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

typedef unsigned int UInt;

class JsonValue_14136C180
{
public:
    UInt size() const noexcept;   // 0x0000000141536E90
    const JsonValue_14136C180& operator[](UInt index) const;   // 0x00000001415371C0
    ValueType type() const { return type_; }
    bool isArray() const { return type_ == nullValue || type_ == arrayValue; }
    bool isObject() const { return type_ == nullValue || type_ == objectValue; }

private:
    void* value_;              // 0x00
    ValueType type_ : 8;       // 0x08
    int allocated_ : 1;
    void* comments_;           // 0x10
};

class StyledStreamWriter_1415321B0
{
public:
    void writeArrayValue(const JsonValue_14136C180& value);

private:
    void writeValue(const JsonValue_14136C180& value);                         // 0x0000000141531C10
    void writeCommentBeforeValue(const JsonValue_14136C180& root);             // 0x0000000141532640
    void writeCommentAfterValueOnSameLine(const JsonValue_14136C180& root);    // 0x00000001415327B0
    static bool hasCommentForValue(const JsonValue_14136C180& value);   // never called: the test before it is always false
    __forceinline bool isMultineArray(const JsonValue_14136C180& value);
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

bool StyledStreamWriter_1415321B0::isMultineArray( const JsonValue_14136C180 &value )
{
   int size = value.size();
   bool isMultiLine = size*3 >= rightMargin_ ;
   childValues_.clear();
   for ( int index =0; index < size  &&  !isMultiLine; ++index )
   {
      const JsonValue_14136C180 &childValue = value[index];
      isMultiLine = isMultiLine  ||
                     ( (childValue.isArray()  ||  childValue.isObject())  &&  
                        childValue.size() > 0 );
   }
   if ( !isMultiLine ) // check if line length > max line length
   {
      childValues_.reserve( size );
      addChildValues_ = true;
      int lineLength = 4 + (size-1)*2; // '[ ' + ', '*n + ' ]'
      for ( int index =0; index < size  &&  !isMultiLine; ++index )
      {
         writeValue( value[index] );
         lineLength += int( childValues_[index].length() );
         isMultiLine = isMultiLine  &&  hasCommentForValue( value[index] );
      }
      addChildValues_ = false;
      isMultiLine = isMultiLine  ||  lineLength >= rightMargin_;
   }
   return isMultiLine;
}

void StyledStreamWriter_1415321B0::pushValue( const std::string &value )
{
   if ( addChildValues_ )
      childValues_.push_back( value );
   else
      *document_ << value;
}

void StyledStreamWriter_1415321B0::writeIndent()
{
   sub_0000000141452600( *document_, '\n' ) << indentString_;
}

void StyledStreamWriter_1415321B0::writeWithIndent( const std::string &value )
{
   writeIndent();
   *document_ << value;
}

void StyledStreamWriter_1415321B0::indent()
{
   indentString_ += indentation_;
}

void StyledStreamWriter_1415321B0::unindent()
{
   indentString_.resize( indentString_.size() - indentation_.size() );
}

// 0x00000001415321B0
void StyledStreamWriter_1415321B0::writeArrayValue( const JsonValue_14136C180 &value )
{
   UInt size = value.size();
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
            const JsonValue_14136C180 &childValue = value[index];
            writeCommentBeforeValue( childValue );
            if ( hasChildValue )
               writeWithIndent( childValues_[index] );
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
            sub_0000000141446F60( *document_, "," );
            writeCommentAfterValueOnSameLine( childValue );
         }
         unindent();
         writeWithIndent( "]" );
      }
      else // output on a single line
      {
         sub_0000000141446F60( *document_, "[ " );
         for ( unsigned index =0; index < size; ++index )
         {
            if ( index > 0 )
               sub_0000000141446F60( *document_, ", " );
            *document_ << childValues_[index];
         }
         sub_0000000141446F60( *document_, " ]" );
      }
   }
}
