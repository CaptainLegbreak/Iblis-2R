// Json::Reader::decodeString from the published source of JsonCpp 0.5.0 (src/lib_json/json_reader.cpp),
// with its class cut down to what is used here. It is JsonCpp's own code, not a reconstruction.
// JsonCpp 0.5.0 is in the public domain.
// iblis: eh:sc

#include <string>
// The two parts of std::string that the game calls through shared copies.
template<> std::string& std::string::assign(const char* pText, size_t nLength);   // 0x00000001407C3660
template<> void std::_Deallocate<16, 0>(void* pMemory, size_t nBytes) noexcept;   // 0x00000001407C3A90

template<> std::string& std::string::append(const char* pText, size_t nLength);   // 0x0000000140BC1380
template<> void std::string::reserve(size_t nCapacity);   // 0x0000000141532C90
template<> void std::string::push_back(char c);   // 0x00000001407C44D0
std::string sub_0000000141532E60(unsigned int cp);   // 0x0000000141532E60
// iblis: differs JsonCpp 0.5.0 declares it with these types; the ABI is the same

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
    bool decodeUnicodeCodePoint(Token& token, Location& current, Location end, unsigned int& unicode);   // 0x0000000141534FC0
    bool decodeString(Token& token, std::string& decoded);
};

// 0x0000000141534D40
bool Reader::decodeString(Token &token, std::string &decoded)
{
   decoded.reserve( token.end_ - token.start_ - 2 );
   Location at = token.start_ + 1; // skip '"'
   Location end = token.end_ - 1;      // do not include '"'
   while ( at != end )
   {
      Char c = *at++;
      if ( c == '"' )
         break;
      else if ( c == '\\' )
      {
         if ( at == end )
            return addError( "Empty escape sequence in string", token, at );
         Char escape = *at++;
         Location current = at;   // only decodeUnicodeCodePoint needs it in memory
         switch ( escape )
         {
         case '"': decoded += '"'; break;
         case '/': decoded += '/'; break;
         case '\\': decoded += '\\'; break;
         case 'b': decoded += '\b'; break;
         case 'f': decoded += '\f'; break;
         case 'n': decoded += '\n'; break;
         case 'r': decoded += '\r'; break;
         case 't': decoded += '\t'; break;
         case 'u':
            {
               unsigned int unicode;
               if ( !decodeUnicodeCodePoint( token, current, end, unicode ) )
                  return false;
               decoded += sub_0000000141532E60(unicode);
               at = current;
            }
            break;
         default:
            return addError( "Bad escape sequence in string", token, at );
         }
      }
      else
      {
         decoded += c;
      }
   }
   return true;
}
