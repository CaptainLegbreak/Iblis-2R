// iblis: eh:sc
#include <string>

namespace std
{
    // iblis: differs the string's own assign under its library name; 0x1407C3660 spells it as a free function
    template <> string& string::assign(const char* const pData, const size_t nSize);   // 0x00000001407C3660
    const char* _Syserror_map(int nCode);   // 0x00000001415483DC
}

// std::_Generic_error_category::message: the text for an errno value.
struct Category_140BC1200
{
    std::string Message(int nCode) const;
};

// 0x0000000140BC1200
std::string Category_140BC1200::Message(int nCode) const
{
    return std::_Syserror_map(nCode);
}
