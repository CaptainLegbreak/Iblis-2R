// Json::StyledWriter::indent from the published source of JsonCpp 0.5.0 (src/lib_json/json_writer.cpp),
// with its classes cut down to what is used here and the members the compiler inlined kept beside it. It is JsonCpp's own
// code, not a reconstruction. JsonCpp 0.5.0 is in the public domain. Its classes are Json::Value and
// Json::StyledWriter; the names here are the ones the other units use.
// iblis: eh:sc

#include <string>

namespace std
{
template <> void _Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> string& string::append(const char* pText, size_t nCount);   // 0x0000000140B47040
}

// The library's constructor for a run of one character stays out of line, under a name of its own.
struct GameString : std::string
{
    GameString(size_t nCount, char c);   // 0x00000001413C1270
};

class StyledWriter_1414A3150
{
public:
    void indent();

private:
    char childValues_[0x20];       // 0x00
    std::string document_;         // 0x20
    std::string indentString_;     // 0x40
    int rightMargin_;              // 0x60
    int indentSize_;               // 0x64
    bool addChildValues_;          // 0x68
};

// 0x00000001414A30E0
void StyledWriter_1414A3150::indent()
{
   indentString_ += GameString( indentSize_, ' ' );
}
