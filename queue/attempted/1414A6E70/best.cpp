// Json::Reader::getFormatedErrorMessages from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <cstring>
#include <deque>
#include <string>

// The parts of std::string that the game calls through shared copies.
template <> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x0000000140752EC0
template <> void* std::_Allocate<16, std::_Default_allocate_traits, 0>(const size_t nBytes);   // 0x0000000140752F30
template <> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x0000000140752A90
template <> std::string& std::string::append(const char* pText, size_t nCount);   // 0x0000000140B47040
template <> std::string& std::string::insert(size_t nAt, const char* pText, size_t nCount);   // 0x00000001413B42F0

[[noreturn]] void sub_0000000140751570();   // 0x0000000140751570
// iblis: differs it throws std::length_error and does not come back
// non-original: noalias, because whole-program optimization saw that the function does not keep the text's pointer
__declspec(noalias) std::string* sub_0000000140B47040(std::string* pThis, const char* pText, size_t nCount);   // 0x0000000140B47040
// iblis: differs std::string::append under its plain address, on the library's own class
template <> __forceinline std::string& std::string::operator+=(const std::string& tRight)
{
    return *sub_0000000140B47040(this, tRight.c_str(), tRight.size());
}
int sub_00000001400D0630(char* pBuffer, const char* pFormat, ...);   // 0x00000001400D0630

class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;

    std::string getFormatedErrorMessages() const;

private:
    struct Token
    {
        int type_;                          // 0x00
        Location start_;                    // 0x08
        Location end_;                      // 0x10
    };
    class ErrorInfo
    {
    public:
        Token token_;                       // 0x00
        std::string message_;               // 0x18
        Location extra_;                    // 0x38
    };
    typedef std::deque<ErrorInfo> Errors;

    void getLocationLineAndColumn(Location location, int& line, int& column) const;
    std::string getLocationLineAndColumn(Location location) const;

    void* nodes_[5];                        // 0x00
    Errors errors_;                         // 0x28
    std::string document_;                  // 0x50
    Location begin_;                        // 0x70
    Location end_;                          // 0x78
};

__forceinline void Reader::getLocationLineAndColumn(Location location, int& line, int& column) const
{
    Location current = begin_;
    Location lastLineStart = current;
    line = 0;
    while (current < location && current != end_)
    {
        Char c = *current++;
        if (c == '\r')
        {
            if (*current == '\n')
                ++current;
            lastLineStart = current;
            ++line;
        }
        else if (c == '\n')
        {
            lastLineStart = current;
            ++line;
        }
    }
    // column & line start at 1
    column = int(location - lastLineStart) + 1;
    ++line;
}

__forceinline std::string Reader::getLocationLineAndColumn(Location location) const
{
    int line, column;
    getLocationLineAndColumn(location, line, column);
    char buffer[18 + 16 + 16 + 1];
    sub_00000001400D0630(buffer, "Line %d, Column %d", line, column);
    return buffer;
}

// 0x00000001414A6E70
std::string Reader::getFormatedErrorMessages() const
{
    std::string formattedMessage;
    for (Errors::const_iterator itError = errors_.begin(); itError != errors_.end(); ++itError)
    {
        const ErrorInfo& error = *itError;
        formattedMessage += std::string(std::move(std::string(std::move(getLocationLineAndColumn(error.token_.start_).insert(0, "* ", 2))).append("\n", 1)));
        const std::string& message = error.message_;
        if (message.max_size() - message.size() < 2)
            sub_0000000140751570();
        formattedMessage += std::string(std::move(std::string(std::_String_constructor_concat_tag{}, message, "  ", 2, message.c_str(), message.size()).append("\n", 1)));
        if (error.extra_)
            formattedMessage += std::string(std::move(std::string(std::move(getLocationLineAndColumn(error.extra_).insert(0, "See ", 4))).append(" for detail.\n", 13)));
    }
    return formattedMessage;
}
