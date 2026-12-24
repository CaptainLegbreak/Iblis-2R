// Json::Reader::decodeUnicodeCodePoint from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <string>
// The two parts of std::string that the game calls through shared copies.
template<> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x00000001407C3660
template<> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x00000001407C3A90

class Reader
{
public:
    typedef char Char;
    typedef const Char* Location;
    class Token;

    bool addError(const std::string& message, Token& token, Location extra = 0);   // 0x00000001415352B0
    bool decodeUnicodeEscapeSequence(Token& token, Location& current, Location end, unsigned int& unicode);   // 0x0000000141535150
    bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode);
};

// 0x0000000141534FC0
bool Reader::decodeUnicodeCodePoint(Token &token, Location &current, Location end, unsigned int &unicode)
{

   if ( !decodeUnicodeEscapeSequence( token, current, end, unicode ) )
      return false;
   if (unicode >= 0xD800 && unicode <= 0xDBFF)
   {
      // surrogate pairs
      if (end - current < 6)
         return addError( "additional six characters expected to parse unicode surrogate pair.", token, current );
      unsigned int surrogatePair;
      if (*(current++) == '\\' && *(current++)== 'u')
      {
         if (decodeUnicodeEscapeSequence( token, current, end, surrogatePair ))
         {
            unicode = 0x10000 + ((unicode & 0x3FF) << 10) + (surrogatePair & 0x3FF);
         } 
         else
            return false;
      } 
      else
         return addError( "expecting another \\u token to begin the second half of a unicode surrogate pair", token, current );
   }
   return true;
}
