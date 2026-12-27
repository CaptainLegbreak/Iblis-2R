// operator<< for a Json::Value (with Json::StyledStreamWriter::write inside it) from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledStreamWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <ostream>
#include <string>
#include <vector>

struct String_1412DD530;
void sub_00000001412DD530(String_1412DD530* pFirst, String_1412DD530* pLast) noexcept;   // 0x00000001412DD530

// The library's operator for a text stays out of line.
std::ostream& sub_00000001413B8920(std::ostream& tStream, const char* pText);   // 0x00000001413B8920

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> string& string::assign(const char* pText, size_t nCount);   // 0x0000000140752A90
template <> __forceinline void _Destroy_range<allocator<string> >(string* pFirst, string* const pLast, allocator<string>&) noexcept
{
    sub_00000001412DD530(reinterpret_cast<String_1412DD530*>(pFirst), reinterpret_cast<String_1412DD530*>(pLast));
}
}

// A std::string made by the shared copy constructor, which takes no marker under its own name.
void sub_0000000140B46FA0(void* pMember, const void* pSource);   // 0x0000000140B46FA0
class CopiedString_1414A44A0
{
public:
    CopiedString_1414A44A0(const std::string& tOther) { sub_0000000140B46FA0(aText, &tOther); }
    ~CopiedString_1414A44A0() { reinterpret_cast<std::string*>(aText)->~basic_string(); }

private:
    alignas(8) char aText[sizeof(std::string)];
};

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

class StyledStreamWriter_1414A44A0
{
public:
    StyledStreamWriter_1414A44A0(std::string indentation = "\t");
    ~StyledStreamWriter_1414A44A0() {}
    void write(std::ostream& out, const JsonValue_1412DD920& root);

private:
    void writeValue(const JsonValue_1412DD920& value);                         // 0x00000001414A35D0
    void writeCommentBeforeValue(const JsonValue_1412DD920& root);             // 0x00000001414A4000
    void writeCommentAfterValueOnSameLine(const JsonValue_1412DD920& root);    // 0x00000001414A4170

    typedef std::vector<std::string> ChildValues;

    ChildValues childValues_;      // 0x00
    std::ostream* document_;       // 0x18
    std::string indentString_;     // 0x20
    int rightMargin_;              // 0x40
    CopiedString_1414A44A0 indentation_;      // 0x48
    bool addChildValues_;          // 0x68
};

__forceinline StyledStreamWriter_1414A44A0::StyledStreamWriter_1414A44A0( std::string indentation )
   : document_(NULL)
   , rightMargin_( 74 )
   , indentation_( indentation )
{
}

__forceinline void StyledStreamWriter_1414A44A0::write( std::ostream &out, const JsonValue_1412DD920 &root )
{
   document_ = &out;
   addChildValues_ = false;
   indentString_ = "";
   writeCommentBeforeValue( root );
   writeValue( root );
   writeCommentAfterValueOnSameLine( root );
   sub_00000001413B8920( *document_, "\n" );
   document_ = NULL; // Forget the stream, for safety.
}

// 0x00000001414A44A0
std::ostream& sub_00000001414A44A0( std::ostream &sout, const JsonValue_1412DD920 &root )
{
   StyledStreamWriter_1414A44A0 writer;
   writer.write(sout, root);
   return sout;
}
